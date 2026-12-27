#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ForgeHUD.generated.h"

namespace Coal { struct Desk; }

UCLASS()
class AForgeHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<UTexture2D>> Prints;
    TSharedPtr<Coal::Desk> Session;
};
