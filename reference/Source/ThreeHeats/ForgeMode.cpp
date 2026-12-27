#include "ForgeMode.h"
#include "ForgeHUD.h"
#include "Modules/ModuleManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "CardBook.h"
#include "Audit.h"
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
    Coal::Report r;
    Coal::Audit(r, FParse::Param(FCommandLine::Get(), TEXT("NegativeControl")));
    const auto save = [](const TCHAR* file, const std::ostringstream& body) {
        const FString text(UTF8_TO_TCHAR(body.str().c_str()));
        return FFileHelper::SaveStringToFile(text, *(FPaths::ProjectSavedDir()/file),
            FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
    };
    const bool written = save(TEXT("Trace.csv"), r.Trace) && save(TEXT("Census.csv"), r.Census)
                      && save(TEXT("Audit.txt"), r.Notes);
    UE_LOG(LogTemp, Display, TEXT("FORGE %s"), UTF8_TO_TCHAR(r.Notes.str().c_str()));
    const bool ok = !r.Failed && written;
    UE_LOG(LogTemp, Display, TEXT("FORGE TEST %s"), ok ? TEXT("PASS") : TEXT("FAIL"));
    FPlatformMisc::RequestExitWithStatus(false, ok ? 0 : 2);
}
