#include "ForgeHUD.h"
#include "Press.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"

namespace Coal {
struct Desk {
    TSharedPtr<const FCompositeFont> Font = Typeface();
    bool Gallery = FParse::Param(FCommandLine::Get(),TEXT("ForgeGallery"));
    int Frames = 0;
    int Focus = 2;
    float Time = 0.f;
};
}

void AForgeHUD::DrawHUD()
{
    Super::DrawHUD();
    using namespace Coal;
    auto* pc=GetOwningPlayerController();
    if (!pc || !Canvas || !Canvas->SizeX || !Canvas->SizeY) return;
    if (!Session) Session=MakeShared<Desk>();
    if (!Load(Prints)) { FPlatformMisc::RequestExitWithStatus(false,3); return; }
    auto& d=*Session;
    d.Time=d.Gallery?1.5f:d.Time+GetWorld()->GetDeltaSeconds();
    if (pc->WasInputKeyJustPressed(EKeys::Escape)) FPlatformMisc::RequestExit(false);
    if (pc->WasInputKeyJustPressed(EKeys::Right)) d.Focus=(d.Focus+1)%Slots;
    if (pc->WasInputKeyJustPressed(EKeys::Left)) d.Focus=(d.Focus+Slots-1)%Slots;
    Press p(*this,Canvas,Prints,d.Font);
    p.Scene(d.Time);
    p.Frame({36,60,310,143});
    p.T(TEXT("三炉成器"),191,100,32,Gold,true,true);
    p.T(TEXT("起始工程   /   牌面检查"),191,142,19);
    p.T(TEXT("原始牌组   CMHWWM"),191,175,16,Gray);
    p.Frame({942,62,302,142});
    p.T(TEXT("零件与图样"),1093,91,21,Gold);
    for (int i=0;i<4;i++) p.Icon(i+4,988+70*i,150,76);
    p.T(TEXT("用方向键逐张检查六个位置。下方会显示卡牌数据。"),640,340,21);
    for (int i=0; i<Slots; ++i) {
        const bool here=d.Focus==i;
        p.CardFace(i,Initial[i],62+i*196,here?362:378,here?TEXT("正在查看"):TEXT("样牌"),here?Gold:Bone);
    }
    const Face& f=Label(Initial[d.Focus]);
    p.Frame({62,625,1156,64});
    p.T(FString::Printf(TEXT("位置 %d    %c    %s    %s"),d.Focus+1,TCHAR(f.Code),f.Name,f.Caption),92,657,22,Gold,false);
    p.T(TEXT("仅供开发起步    ← → 切换    Esc 退出"),995,657,18,Gray);
    if (d.Gallery) {
        ++d.Frames;
        if (d.Frames==12) Snap(TEXT("Starter"));
        if (d.Frames>15 && !FScreenshotRequest::IsScreenshotRequested()) {
            UE_LOG(LogTemp,Display,TEXT("FORGE GALLERY PASS"));
            FPlatformMisc::RequestExitWithStatus(false,0);
        }
    }
}
