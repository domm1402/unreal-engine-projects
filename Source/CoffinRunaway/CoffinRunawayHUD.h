#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "CoffinRunawayHUD.generated.h"
UCLASS()
class COFFINRUNAWAY_API ACoffinRunawayHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
