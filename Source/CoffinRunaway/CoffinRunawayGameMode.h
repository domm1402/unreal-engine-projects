#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CoffinRunawayGameMode.generated.h"

UCLASS()
class COFFINRUNAWAY_API ACoffinRunawayGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ACoffinRunawayGameMode();
    virtual void BeginPlay() override;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Course")
    int32 StairCount = 38;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Course")
    float StepLength = 360.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Course")
    float StepDrop = 82.f;
private:
    void BuildCourse();
    AActor* AddBlock(const FVector& Location, const FVector& Scale, const FRotator& Rotation, const FLinearColor& Color, bool bPhysics=false);
};
