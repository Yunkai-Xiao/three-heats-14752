"""Optional capture pass following Run.ps1 -Action Film. Writes a new MP4 inside Saved."""
from pathlib import Path
from fractions import Fraction
import csv
import wave
import hashlib

import av
import numpy as np
from PIL import Image

folder = Path(__file__).resolve().parents[1] / "reference" / "Saved"
movie = folder / "Workshop.mp4"
still = sorted((folder / "Film").glob("*.png"))
with (folder / "Film.csv").open(encoding="utf8") as source:
    log = list(csv.DictReader(source))
assert len(log) == 22 and all(r["ok"] == "1" for r in log)
assert len(still) == 1+int(log[-1]["frame"])
assert all(path.name == f"{n:04d}.png" for n,path in enumerate(still))
with wave.open(str(folder / "BouncedWavFiles" / "Film.wav")) as handle:
    rate = handle.getframerate()
    assert (handle.getnchannels(), handle.getsampwidth(), rate) == (2, 2, 48000)
    audio = np.frombuffer(handle.readframes(handle.getnframes()),dtype="<i2").reshape(-1,2)
# The non-realtime mixer supplies about 1/30 second per captured image on this build.
# Measure one onset per input and align the recording once. Never retime individual effects.
fps = 30
starts = np.flatnonzero(np.abs(audio.astype(np.int32)).max(axis=1) > 250)
onsets = starts[np.r_[True, np.diff(starts)>rate//10]] / rate
actions = np.array([43]+[int(r["frame"])+2 for r in log[:-1]]) / fps
nearest = np.abs(actions[:,None] - onsets[None,:]).argmin(axis=1)
errors = actions - onsets[nearest]
delay = round(float(np.median(errors))*rate)
deviation = np.abs(errors-delay/rate).max()
assert 0 <= delay < rate//4 and deviation < .030, "Unexpected audio clock. Check mixer rate and capture flags."
audio = np.pad(audio,((delay,rate),(0,0)))[:len(still)*rate//fps]
assert len(audio) == len(still)*rate//fps
audio = np.clip(audio.astype(np.float32)*4/32768, -.93, .93)
print(f"sample offset={delay} worst onset error={deviation*1000:.2f} ms",flush=True)
with av.open(str(movie),"w",options={"movflags":"+faststart"}) as out:
    video = out.add_stream("libx264",rate=fps)
    video.width, video.height, video.pix_fmt = 1280,720,"yuv420p"
    video.options = {"crf":"17","preset":"fast","threads":"4"}
    sound = out.add_stream("aac",rate=rate)
    sound.layout, sound.bit_rate = "stereo",144000
    pos = 0
    for i, file in enumerate(still):
        with Image.open(file) as im:
            assert im.size == (1280,720)
            frame = av.VideoFrame.from_image(im)
        frame.pts = i
        frame.time_base = Fraction(1,fps)
        for packet in video.encode(frame):
            out.mux(packet)
        while pos < min(len(audio),(i+1)*rate//fps):
            block = np.ascontiguousarray(audio[pos:pos+1024].T)
            pcm = av.AudioFrame.from_ndarray(block,format="fltp",layout="stereo")
            pcm.pts, pcm.sample_rate, pcm.time_base = pos,rate,Fraction(1,rate)
            for packet in sound.encode(pcm):
                out.mux(packet)
            pos += block.shape[1]
    for stream in (video,sound):
        for packet in stream.encode():
            out.mux(packet)
with av.open(str(movie)) as check:
    st = check.streams.video[0]
    assert (st.width,st.height,st.average_rate) == (1280,720,30)
    count=0
    for frame in check.decode(st):
        assert frame.pts*frame.time_base == Fraction(count,fps)
        count+=1
    assert count == len(still)
with av.open(str(movie)) as check:
    samples = np.concatenate([f.to_ndarray() for f in check.decode(audio=0)],axis=1)
    peak = np.abs(samples).max()
    assert .08 < peak < 1 and abs(samples.shape[1]-len(audio)) <= 1024
print(f"Decoded {count} frames, {count/fps:.3f} s, stereo peak={peak:.3f}")
print(movie.name, movie.stat().st_size, hashlib.sha256(movie.read_bytes()).hexdigest())
