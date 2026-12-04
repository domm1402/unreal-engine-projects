#include "CoffinPawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

ACoffinPawn::ACoffinPawn()
{
    PrimaryActorTick.bCanEverTick = true;
    PhysicsHull = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PhysicsHull"));
    SetRootComponent(PhysicsHull);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) PhysicsHull->SetStaticMesh(Cube.Object);
    PhysicsHull->SetRelativeScale3D(FVector(2.8f, 1.25f, 0.62f));
    PhysicsHull->SetSimulatePhysics(true);
    PhysicsHull->SetMassOverrideInKg(NAME_None, ClosedMass, true);
    PhysicsHull->SetLinearDamping(0.12f);
    PhysicsHull->SetAngularDamping(2.2f);
    PhysicsHull->SetCollisionProfileName(TEXT("PhysicsActor"));
    PhysicsHull->SetNotifyRigidBodyCollision(true);

    CoffinShell = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CoffinShell"));
    CoffinShell->SetupAttachment(PhysicsHull);
    if (Cube.Succeeded()) CoffinShell->SetStaticMesh(Cube.Object);
    CoffinShell->SetRelativeScale3D(FVector(2.85f, 1.28f, 0.64f));
    CoffinShell->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    CoffinShell->SetSimulatePhysics(false);

    CoffinLid = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CoffinLid"));
    CoffinLid->SetupAttachment(PhysicsHull);
    if (Cube.Succeeded()) CoffinLid->SetStaticMesh(Cube.Object);
    CoffinLid->SetRelativeLocation(FVector(-82.f, 0.f, 58.f));
    CoffinLid->SetRelativeScale3D(FVector(1.18f, 1.27f, 0.10f));
    CoffinLid->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    CoffinLid->SetSimulatePhysics(false);

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(PhysicsHull);
    CameraBoom->TargetArmLength = 760.f;
    CameraBoom->SetRelativeRotation(FRotator(-18.f, 0.f, 0.f));
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 5.f;
    CameraBoom->bDoCollisionTest = true;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom);
    AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void ACoffinPawn::BeginPlay()
{
    Super::BeginPlay();
    StartTransform = GetActorTransform();
    bHasStartTransform = true;
    SetLidClosed(false);
}

void ACoffinPawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!PhysicsHull) return;
    const FVector Velocity = PhysicsHull->GetPhysicsLinearVelocity();
    const float Speed = Velocity.Size();
    const FVector Forward = PhysicsHull->GetForwardVector();
    if (FMath::Abs(ThrottleInput) > KINDA_SMALL_NUMBER && Speed < MaxSpeed)
        PhysicsHull->AddForce(Forward * ThrottleInput * DriveForce);
    const float SpeedFactor = FMath::Clamp(Speed / 900.f, 0.25f, 1.35f);
    if (FMath::Abs(SteeringInput) > KINDA_SMALL_NUMBER)
        PhysicsHull->AddTorqueInRadians(FVector(0.f, 0.f, SteeringInput * SteeringTorque * SpeedFactor));
    if (bBraking) PhysicsHull->SetPhysicsLinearVelocity(Velocity * FMath::Pow(BrakeStrength, DeltaSeconds * 60.f));
    if (!bLidClosed && Velocity.Z > 0.f)
        PhysicsHull->AddForce(FVector(0.f, 0.f, OpenLift));
    if (!bLidClosed)
        PhysicsHull->AddForce(-Velocity * OpenDrag * 850.f);
    DistanceTravelled += Velocity.Size() * DeltaSeconds;
    UpdateLidVisual(DeltaSeconds);
    if (FollowCamera)
    {
        const float TargetFov = FMath::GetMappedRangeValueClamped(FVector2D(0.f, MaxSpeed), FVector2D(88.f, 106.f), Speed);
        FollowCamera->SetFieldOfView(FMath::FInterpTo(FollowCamera->FieldOfView, TargetFov, DeltaSeconds, 2.f));
    }
}

void ACoffinPawn::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis(TEXT("Drive"), this, &ACoffinPawn::Drive);
    Input->BindAxis(TEXT("Steer"), this, &ACoffinPawn::Steer);
    Input->BindAction(TEXT("Lid"), IE_Pressed, this, &ACoffinPawn::LidPressed);
    Input->BindAction(TEXT("Lid"), IE_Released, this, &ACoffinPawn::LidReleased);
    Input->BindAction(TEXT("Brake"), IE_Pressed, this, &ACoffinPawn::BrakePressed);
    Input->BindAction(TEXT("Brake"), IE_Released, this, &ACoffinPawn::BrakeReleased);
    Input->BindAction(TEXT("Restart"), IE_Pressed, this, &ACoffinPawn::RestartRun);
}
void ACoffinPawn::Drive(float V) { ThrottleInput = V; }
void ACoffinPawn::Steer(float V) { SteeringInput = V; }
void ACoffinPawn::BrakePressed() { bBraking = true; }
void ACoffinPawn::BrakeReleased() { bBraking = false; }
void ACoffinPawn::LidPressed() { SetLidClosed(true); }
void ACoffinPawn::LidReleased() { SetLidClosed(false); }

void ACoffinPawn::SetLidClosed(bool bClosed)
{
    bLidClosed = bClosed;
    if (PhysicsHull)
    {
        PhysicsHull->SetMassOverrideInKg(NAME_None, bClosed ? ClosedMass : OpenMass, true);
        PhysicsHull->SetLinearDamping(bClosed ? 0.12f : 0.85f);
    }
    TargetLidAngle = bClosed ? 0.f : -62.f;
}
void ACoffinPawn::UpdateLidVisual(float DeltaSeconds)
{
    LidAngle = FMath::FInterpTo(LidAngle, TargetLidAngle, DeltaSeconds, 7.f);
    if (CoffinLid) CoffinLid->SetRelativeRotation(FRotator(LidAngle, 0.f, 0.f));
}
void ACoffinPawn::RestartRun()
{
    if (bHasStartTransform)
    {
        PhysicsHull->SetPhysicsLinearVelocity(FVector::ZeroVector);
        PhysicsHull->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
        SetActorTransform(StartTransform);
        SetLidClosed(false);
        DistanceTravelled = 0.f;
    }
}
