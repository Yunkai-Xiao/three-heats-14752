#include "ForgeHUD.h"
#include "Desk.h"
#include "Layout.h"
#include "ProvePlay.h"
#include "Engine/World.h"
#include "InputCoreTypes.h"
#include "InputKeyEventArgs.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWaveProcedural.h"
#include "Components/AudioComponent.h"
#include "AudioMixerBlueprintLibrary.h"

namespace Coal {
// Short non-musical contact sounds: a paper flick, a latch, wet hiss and metal impact.
static void Contact(UWorld* world,Noise which) {
    if (which==Noise::None || !world->GetAudioDevice().IsValid()) return;
    const int n=which==Noise::Clang?11400:which==Noise::Scorch?12300:which==Noise::Steam?8900:
        which==Noise::Card?1900:which==Noise::Lock?3800:4900;
    auto* pcm=NewObject<USoundWaveProcedural>();
    pcm->NumChannels=1; pcm->SetSampleRate(24000);
    TArray<int16> samples; samples.SetNumUninitialized(n);
    FRandomStream rng(347+int(which));
    float low=0, prev=0;
    for (int i=0;i<n;++i) {
        const float t=i/24000.f,u=float(i)/n;
        float r=rng.FRandRange(-1,1);
        low=.84f*low+.16f*r;
        const float hiss=r-prev; prev=r;
        const float fade=(1-u)*(1-u)*FMath::Min(1.f,900*t);
        float v=0;
        switch (which) {
        case Noise::Clang:
            v=(r+low)*FMath::Exp(-130*t)+.29f*FMath::Sin(t*8399)+.24f*FMath::Sin(t*13567)
                +.4f*FMath::Sin(t*1951)*FMath::Exp(-17*t);break;
        case Noise::Steam: v=.37f*hiss*FMath::Min(.99f,44*t)+low;break;
        case Noise::Dull: v=low+FMath::Sin((1030-1800*t)*t)*FMath::Exp(-26*t);break;
        case Noise::Charcoal: v=low*1.8f+(r>.93f?.48f:0);break;
        case Noise::Gravel: v=(low+(.38f*r))*(u<.13f||(u>.27f&&u<.32f)||(u>.47f&&u<.59f)?1.2f:.2f);break;
        case Noise::Scorch: v=low*2.f+.4f*hiss*FMath::Exp(-20*t);break;
        case Noise::Lock: v=(r*.6f+low*1.6f)*(u<.09f||(u>.41f&&u<.58f)?1.4f:.1f);break;
        case Noise::Card: v=(hiss*.29f+low)*FMath::Min(1.f,u*6);break;
        default: v=(low+.23f*r)*FMath::Min(1.f,u*8);break;
        }
        samples[i]=int16(8000*fade*v);
    }
    pcm->QueueAudio(reinterpret_cast<uint8*>(samples.GetData()),n*2);
    if (auto* c=UGameplayStatics::SpawnSound2D(world,pcm)) c->FadeOut(n/24000.f+.02f,0.f);
}
static FKey Map(int k) {
    switch (k) {
    case One:return EKeys::One; case Two:return EKeys::Two; case Three:return EKeys::Three;
    case Four:return EKeys::Four; case Five:return EKeys::Five; case Six:return EKeys::Six;
    case Q:return EKeys::Q; case E:return EKeys::E;
    case Undo:return EKeys::Z; case Restore:return EKeys::X;
    case Go:return EKeys::Enter; case Space:return EKeys::SpaceBar;
    case Left:return EKeys::Left; case Right:return EKeys::Right;
    case Back:return EKeys::Escape; case Clear:return EKeys::BackSpace;
    case Retry:return EKeys::R; case Menu:return EKeys::B;
    case Guide:return EKeys::F1; case Sound:return EKeys::M;
    case Training:return EKeys::T; case Alternate:return EKeys::N;
    case StampKey:return EKeys::G; case Book:return EKeys::Tab;
    }
    return EKeys::Invalid;
}
static void Keys(Desk& d,APlayerController* pc,Press& p) {
    bool exitNow=false;
    for (int k=One;k<=Book;++k) {
        if (pc->WasInputKeyJustPressed(Map(k))) {
            d.Keyboard=true;
            exitNow |= d.Input(k);
        }
    }
    if (pc->WasInputKeyJustPressed(EKeys::RightMouseButton)) d.Input(Clear);
    exitNow |= d.Pointer(p,pc->WasInputKeyJustPressed(EKeys::LeftMouseButton),
                          pc->WasInputKeyJustReleased(EKeys::LeftMouseButton));
    if (exitNow && !d.Driving) FPlatformMisc::RequestExit(false);
}
}

#include "Misc/FileHelper.h"
#include "Pilot.h"
#if WITH_EDITOR
#include "PointerProof.h"
#endif

void AForgeHUD::DrawHUD()
{
    Super::DrawHUD();
    using namespace Coal;
    auto* pc=GetOwningPlayerController();
    if (!pc || !Canvas || !Canvas->SizeX || !Canvas->SizeY) return;
    if (!Session) {
        Session=MakeShared<Desk>();
        Session->Gallery=FParse::Param(FCommandLine::Get(),TEXT("ForgeGallery"));
        Session->Driving=FParse::Param(FCommandLine::Get(),TEXT("ForgeInput"));
        Session->Movie=FParse::Param(FCommandLine::Get(),TEXT("ForgeMovie"));
        Session->Driving |= Session->Movie;
        pc->bShowMouseCursor=!Session->Gallery && !Session->Driving;
        FInputModeGameAndUI input;
        input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock).SetHideCursorDuringCapture(false);
        pc->SetInputMode(input);
    }
    if (!Load(Prints)) { FPlatformMisc::RequestExitWithStatus(false,3); return; }
    auto& d=*Session;
    Press p(*this,Canvas,Prints,d.Font);
    if (d.Gallery) {
#if WITH_EDITOR
        if (d.Count==0 && d.SceneIndex==0) {
            d.Valid &= PointerProof(p);
            p.MX=p.MY=-1;
        }
#endif
        if (d.Count==0) Arrange(d);
    } else {
        float x=0,y=0;
        if (!d.Driving && pc->GetMousePosition(x,y)) p.Mouse(x,y);
        const float dt=d.Driving?(d.Movie?1.f/24:.18f):FMath::Min(.10f,GetWorld()->GetDeltaSeconds());
        d.Cue=Noise::None;
        d.Metronome(dt);
        Keys(d,pc,p);
        if (d.Audio) Contact(GetWorld(),d.Cue);
    }
    Layout(p,d).PaintDesk();
    if (d.Gallery) TakePhoto(d);
    else if (d.Driving) Pilot(d,pc,p,GetWorld());
}
