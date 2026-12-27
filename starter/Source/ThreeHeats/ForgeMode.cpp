#include "ForgeMode.h"
#include "ForgeHUD.h"
#include "Modules/ModuleManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "CardBook.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, ThreeHeats, "ThreeHeats");

AForgeMode::AForgeMode()
{
    DefaultPawnClass = nullptr;
    HUDClass = AForgeHUD::StaticClass();
}

void AForgeMode::StartPlay()
{
    Super::StartPlay();
    if (!FParse::Param(FCommandLine::Get(), TEXT("ForgeProof"))) return;
    using namespace Coal;
    FString line;
    for (Card c : Initial) line.AppendChar(TCHAR(Label(c).Code));
    const bool ok = line==TEXT("CMHWWM") && Slots==6 && Stock{}.Heat==1 && Target==5;
    UE_LOG(LogTemp, Display, TEXT("FORGE STARTER %s"), ok ? TEXT("PASS") : TEXT("FAIL"));
    FPlatformMisc::RequestExitWithStatus(false, ok ? 0 : 2);
}
