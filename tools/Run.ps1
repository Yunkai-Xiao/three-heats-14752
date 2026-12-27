[CmdletBinding()]
param(
    [ValidateSet("All","Build","Test","Play","Starter","Controls","Gallery","Sound","Film")]
    [string]$Action="Test",
    [string]$Engine=$env:UE_ROOT,
    [switch]$NoBuild,
    [switch]$NegativeControl
)
$ErrorActionPreference="Stop"
$root=Split-Path $PSScriptRoot -Parent
if ($NegativeControl -and $Action -ne "Test") { throw "Use NegativeControl only with Test." }
if (!$Engine) {
    $reg=Get-ItemProperty 'HKLM:\SOFTWARE\EpicGames\Unreal Engine\5.9' -ErrorAction SilentlyContinue
    foreach ($candidate in @($reg.InstalledDirectory,"$env:ProgramFiles\Epic Games\UE_5.9",'D:\Epic Games\UE_5.9')) {
        if ($candidate -and (Test-Path -LiteralPath "$candidate\Engine\Build\Build.version")) {
            $Engine=$candidate
            break
        }
    }
}
if (!$Engine) { throw "Point UE_ROOT or -Engine to the folder that contains Engine." }
$engineDir=Join-Path $Engine 'Engine'
$v=Get-Content -Raw -LiteralPath "$engineDir\Build\Build.version" | ConvertFrom-Json
if ("$($v.MajorVersion).$($v.MinorVersion).$($v.PatchVersion)" -ne '5.9.0') { throw "Use UE 5.9.0." }
$exe="$engineDir\Binaries\Win64\UnrealEditor-Cmd.exe"
$ubt="$engineDir\Build\BatchFiles\Build.bat"
foreach ($required in @($exe,$ubt,"$engineDir\Content\Slate\Fonts\DroidSansFallback.ttf")) {
    if (!(Test-Path -LiteralPath $required -PathType Leaf)) { throw "File missing: $required" }
}
$common=@('-game','-nosplash','-NoP4','-NoLiveCoding','-NoAnalytics','-NoSteam','-NoScreenMessages','-NoLogTimes')
$wide=@('-windowed','-ResX=1280','-ResY=720','-ForceRes','-d3d11')
$allImages=@('Title','Plan','Choose','Upgrade','Cold','Locked','Strike','Carry','LastNight',
    'Delivery','Journal','Practice','Short','Damage','Handbook','Pause','Offer','Seal','Perfect','Receipt')

function Invoke-HeatRun([string]$name,[string[]]$flags,[string]$marker,[string[]]$outputs=@(),[switch]$Listen) {
    $log=Join-Path $save ("Forge-{0}-{1}.log" -f $name,[Guid]::NewGuid().ToString("N"))
    $params=@($project)+$common+@('-unattended','-stdout',"-AbsLog=$log")+$flags
    if (!$Listen) { $params+='-NoSound' }
    $begin=[DateTime]::UtcNow
    & $exe @params | Out-Null
    $status=$LASTEXITCODE
    $rows=@(Select-String -LiteralPath $log -Pattern 'LogTemp: (Display|Warning): FORGE ' |
        ForEach-Object { $_.Line -replace '^.*LogTemp: (Display|Warning): ','' })
    foreach ($row in $rows) {
        if ($row -notmatch 'FORGE (PHOTO|KEY)' -or $row -match 'FAIL') {Write-Host $row}
    }
    if ($status -ne 0 -or $rows -notcontains $marker -or $rows -match ' FAIL$') {
        Write-Host "Failed $name. Exit $status. Details in $log"
        exit 2
    }
    foreach ($output in $outputs) {
        $item=Get-Item -LiteralPath (Join-Path $save $output)
        if ($item.LastWriteTimeUtc -lt $begin -or $item.Length -lt 70) { throw "Missing fresh output: $output" }
    }
    Set-Content -Encoding ascii -LiteralPath "$save\$name.txt" -Value $rows
}

function Test-ProofImages([string[]]$names,[int]$width,[int]$height) {
    Add-Type -AssemblyName System.Drawing
    $scale=[Math]::Min($width/1280.0,$height/720.0)
    $pad=($height-720*$scale)/2
    $fingerprints=@{}
    $minInk=100000
    $minColors=100000
    foreach ($key in $names) {
        $pic=[Drawing.Bitmap]::new("$save\$key.png")
        try {
            if ($pic.Width -ne $width -or $pic.Height -ne $height) {throw "Unexpected size: $key"}
            $colors=@{}
            $pixels=[Collections.Generic.List[int]]::new()
            for ($y=4; $y -lt $height; $y+=8) {
                for ($x=5; $x -lt $width; $x+=9) {
                    $n=$pic.GetPixel($x,$y).ToArgb()
                    $colors[$n]=1
                    $pixels.Add($n)
                }
            }
            if ($colors.Count -lt 80) {throw "Empty or low-color: $key"}
            $hash=$pixels -join ','
            if ($fingerprints.ContainsKey($hash)) {throw "Duplicate: $key and $($fingerprints[$hash])"}
            $fingerprints[$hash]=$key
            $minColors=[Math]::Min($minColors,[int]$colors.Count)
            # Test a text-only area too. A perfect background is not proof of a working font.
            $zone=@(478,14,792,46)
            if ($key -eq 'Starter') {$zone=@(90,82,289,121)}
            if ($key -eq 'Title') {$zone=@(485,332,793,389)}
            if ($key -in 'Delivery','Short','Damage','Perfect','Carry') {$zone=@(368,153,907,199)}
            if ($key -in 'Seal','Journal','Receipt','Handbook','Practice') {$zone=@(465,87,818,140)}
            if ($key -eq 'Pause') {$zone=@(482,213,798,262)}
            $ink=0
            for ($y=[int]($pad+$zone[1]*$scale);$y -lt ($pad+$zone[3]*$scale);$y+=2) {
                for ($x=[int]($zone[0]*$scale);$x -lt $zone[2]*$scale;$x+=2) {
                    $pixel=$pic.GetPixel($x,$y)
                    if ($pixel.R -gt 163 -and $pixel.G -gt 110 -and $pixel.B -gt 44) {++$ink}
                }
            }
            if ($ink -lt 26) {throw "Header text possibly missing: $key ($ink samples)"}
            $minInk=[Math]::Min($minInk,[int]$ink)
        } finally { $pic.Dispose() }
    }
    "FORGE pixels ${width}x${height} count=$($names.Count) unique=$($fingerprints.Count) min-colors=$minColors min-text=$minInk PASS"
}

$parts=if ($Action -in 'Build','All','Gallery') { @('starter','reference') } elseif ($Action -eq 'Starter') { 'starter' } else { 'reference' }
foreach ($part in $parts) {
    $project=Join-Path $root "$part\ThreeHeats.uproject"
    $save=Join-Path $root "$part\Saved"
    New-Item -ItemType Directory -Force -Path $save | Out-Null
    Write-Host "ThreeHeats | UE 5.9.0 CL $($v.Changelist) | $part | $Action"
    if (!$NoBuild) {
        & $ubt ThreeHeatsEditor Win64 Development "-Project=$project" -WaitMutex -NoHotReloadFromIDE -MaxParallelActions=5 -NoUBA -NoUBALocal
        if ($LASTEXITCODE -ne 0) { exit 1 }
    }
    if ($Action -in 'Play','Starter') {
        $params=@($project)+$common+$wide
        & $exe @params | Out-Null
        exit $LASTEXITCODE
    }
    if ($Action -in 'All','Test') {
        $flags=@('-nullrhi','-ForgeProof')
        if ($NegativeControl) { $flags+='-NegativeControl' }
        if ($part -eq 'starter') {
            Invoke-HeatRun 'Smoke' $flags 'FORGE STARTER PASS'
        } else {
            Invoke-HeatRun 'Logic' $flags 'FORGE TEST PASS' @('Trace.csv','Census.csv','Audit.txt')
            $trace=Import-Csv -LiteralPath "$save\Trace.csv"
            $census=Import-Csv -LiteralPath "$save\Census.csv"
            if ($trace.Count -ne 48 -or $census.Count -ne 4096 -or ($census.deck| Sort-Object -Unique).Count -ne 4096) {
                throw "Wrong number of draws or decks."
            }
            Get-Content -LiteralPath "$save\Audit.txt"
        }
    }
    if ($Action -in 'Controls','All','Sound','Film' -and $part -eq 'reference') {
        $opts=$wide+@('-RenderOffscreen','-UseFixedTimeStep')
        if ($Action -eq 'Film') {
            New-Item -ItemType Directory -Force -Path "$save\Film" | Out-Null
            $opts+=@('-ForgeMovie','-ForgeSound','-NonRealtimeAudio','-FPS=24')
            Invoke-HeatRun 'Movie' $opts 'FORGE MOVIE PASS' @('Film.csv','Film\0000.png','Film\0996.png','BouncedWavFiles\Film.wav') -Listen
            if ((Get-ChildItem -LiteralPath "$save\Film" -Filter '*.png' -File).Count -ne 997) {throw "Check Film for missing or extra frames."}
        } else {
            $opts+=@('-ForgeInput','-FPS=60')
            if ($Action -eq 'Sound') {
                $wav='BouncedWavFiles\Contacts.wav'
                Invoke-HeatRun 'Mixer' ($opts+@('-ForgeSound','-NonRealtimeAudio')) 'FORGE INPUT PASS' @($wav,'Inputs.csv') -Listen
                $pcm=[IO.File]::ReadAllBytes("$save\$wav")
                $hits=0
                for ($i=4096; $i -lt $pcm.Length; $i+=101) {if ($pcm[$i]) {++$hits}}
                if ($pcm.Length -lt 192000 -or $hits -lt 100) {throw 'Mixer produced no usable signal.'}
                Write-Host "FORGE mixer bytes=$($pcm.Length) nonzero-samples=$hits PASS"
            } else {
                Invoke-HeatRun 'Controller' $opts 'FORGE INPUT PASS' @('Inputs.csv')
            }
            $inputs=Import-Csv -LiteralPath "$save\Inputs.csv"
            if ($inputs.Count -ne 84 -or $inputs.ok -contains '0' -or $inputs[-1].stamps -ne '3') {throw "Controller route failed."}
            Write-Host "FORGE controller actions=$($inputs.Count) final-plates=$($inputs[-1].plates) stamps=$($inputs[-1].stamps)"
        }
    }
    if ($Action -in 'Gallery','All') {
        $names=if ($part -eq 'starter') { @('Starter') } else { $allImages }
        $expected=@($names | ForEach-Object { "$_.png" })
        $screens=@()
        foreach ($format in @('classic','wide')) {
            if ($format -eq 'wide') { $size=$wide;$w=1280;$h=720 }
            else { $size=@('-windowed','-ResX=1024','-ResY=768','-ForceRes','-d3d11');$w=1024;$h=768 }
            Invoke-HeatRun "Proof-$format" ($size+@('-RenderOffscreen','-ForgeGallery')) 'FORGE GALLERY PASS' $expected
            if ($part -eq 'reference' -and !(Select-String -Quiet -LiteralPath "$save\Proof-$format.txt" -Pattern 'FORGE POINT .*failures=0$')) {
                throw 'No pointer proof'
            }
            $screens+=Test-ProofImages $names $w $h
            if ($format -eq 'classic') {
                New-Item -ItemType Directory -Force -Path "$save\Classic" | Out-Null
                foreach ($image in $expected) { Copy-Item -LiteralPath "$save\$image" -Destination "$save\Classic" -Force }
            }
        }
        $screens | ForEach-Object {Write-Host $_}
        Set-Content -LiteralPath "$save\Pictures.txt" -Encoding ascii -Value $screens
    }
}
Write-Host "ThreeHeats $Action OK"
exit 0
