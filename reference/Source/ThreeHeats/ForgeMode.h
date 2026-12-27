#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ForgeMode.generated.h"

UCLASS()
class AForgeMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AForgeMode();
    virtual void StartPlay() override;
};
