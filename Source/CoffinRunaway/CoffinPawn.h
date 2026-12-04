#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "CoffinPawn.generated.h"

UCLASS()
class COFFINRUNAWAY_API ACoffinPawn : public APawn
{
    GENERATED_BODY()
public:
    ACoffinPawn();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintCallable, Category="Coffin|Handling")
    void SetLidClosed(bool bClosed);
    UFUNCTION(BlueprintPure, Category="Coffin|Handling")
    bool IsLidClosed() const { return bLidClosed; }
    UFUNCTION(BlueprintCallable, Category="Coffin|Run")
    void RestartRun();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Coffin")
    TObjectPtr<class UStaticMeshComponent> PhysicsHull;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Coffin")
    TObjectPtr<class UStaticMeshComponent> CoffinShell;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Coffin")
    TObjectPtr<class UStaticMeshComponent> CoffinLid;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<class USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<class UCameraComponent> FollowCamera;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Coffin|Handling")
    float DriveForce = 220000.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Coffin|Handling")
    float SteeringTorque = 1050000.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Coffin|Handling")
    float MaxSpeed = 5200.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Coffin|Handling")
    float BrakeStrength = 0.88f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Coffin|Lid")
    float ClosedMass = 280.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Coffin|Lid")
    float OpenMass = 125.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Coffin|Lid")
    float OpenDrag = 1.25f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Coffin|Lid")
    float OpenLift = 65000.f;
    UPROPERTY(BlueprintReadOnly, Category="Coffin|Run")
    float DistanceTravelled = 0.f;

private:
    void Drive(float Value);
    void Steer(float Value);
    void BrakePressed();
    void BrakeReleased();
    void LidPressed();
    void LidReleased();
    void UpdateLidVisual(float DeltaSeconds);
    float ThrottleInput = 0.f;
    float SteeringInput = 0.f;
    float LidAngle = 0.f;
    float TargetLidAngle = 0.f;
    bool bLidClosed = false;
    bool bBraking = false;
    bool bHasStartTransform = false;
    FTransform StartTransform;
};
