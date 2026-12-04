#include "CoffinRunawayGameMode.h"
#include "CoffinPawn.h"
#include "CoffinRunawayHUD.h"
#include "Engine/World.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/PlayerStart.h"

ACoffinRunawayGameMode::ACoffinRunawayGameMode()
{
    DefaultPawnClass = ACoffinPawn::StaticClass();
    HUDClass = ACoffinRunawayHUD::StaticClass();
}
void ACoffinRunawayGameMode::BeginPlay()
{
    Super::BeginPlay();
    BuildCourse();
}
AActor* ACoffinRunawayGameMode::AddBlock(const FVector& Location, const FVector& Scale, const FRotator& Rotation, const FLinearColor& Color, bool bPhysics)
{
    UWorld* World = GetWorld();
    if (!World) return nullptr;
    AStaticMeshActor* Actor = World->SpawnActor<AStaticMeshActor>(Location, Rotation);
    if (!Actor) return nullptr;
    UStaticMeshComponent* Mesh = Actor->GetStaticMeshComponent();
    static UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    static UMaterialInterface* BaseMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    Mesh->SetStaticMesh(CubeMesh);
    if (BaseMat) Mesh->SetMaterial(0, BaseMat);
    Actor->SetActorScale3D(Scale);
    Mesh->SetCollisionProfileName(bPhysics ? TEXT("PhysicsActor") : TEXT("BlockAll"));
    Mesh->SetSimulatePhysics(bPhysics);
    UMaterialInstanceDynamic* Mat = Mesh->CreateAndSetMaterialInstanceDynamic(0);
    if (Mat) Mat->SetVectorParameterValue(TEXT("Color"), Color);
    return Actor;
}
void ACoffinRunawayGameMode::BuildCourse()
{
    AddBlock(FVector(-450.f,0.f,80.f), FVector(18.f,15.f,1.f), FRotator::ZeroRotator, FLinearColor(0.12f,0.025f,0.035f));
    AddBlock(FVector(900.f,0.f,-30.f), FVector(18.f,13.f,0.15f), FRotator::ZeroRotator, FLinearColor(0.48f,0.025f,0.045f));
    for (int32 I=0; I<StairCount; ++I)
    {
        const float X = 1500.f + I*StepLength;
        const float Z = -120.f - I*StepDrop;
        AddBlock(FVector(X,0.f,Z), FVector(2.0f,12.f,0.55f), FRotator::ZeroRotator, FLinearColor(0.34f,0.30f,0.35f));
        AddBlock(FVector(X,0.f,Z+28.f), FVector(1.95f,11.5f,0.035f), FRotator::ZeroRotator, FLinearColor(0.30f,0.015f,0.035f));
        AddBlock(FVector(X,720.f,Z+110.f), FVector(2.0f,0.28f,2.2f), FRotator::ZeroRotator, FLinearColor(0.11f,0.09f,0.12f));
        AddBlock(FVector(X,-720.f,Z+110.f), FVector(2.0f,0.28f,2.2f), FRotator::ZeroRotator, FLinearColor(0.11f,0.09f,0.12f));
        if (I%5==0)
        {
            AddBlock(FVector(X,850.f,Z+340.f), FVector(0.8f,0.8f,3.5f), FRotator::ZeroRotator, FLinearColor(0.08f,0.07f,0.09f));
            AddBlock(FVector(X,-850.f,Z+340.f), FVector(0.8f,0.8f,3.5f), FRotator::ZeroRotator, FLinearColor(0.08f,0.07f,0.09f));
            AddBlock(FVector(X,850.f,Z+530.f), FVector(1.3f,1.3f,0.35f), FRotator::ZeroRotator, FLinearColor(0.55f,0.34f,0.08f));
            AddBlock(FVector(X,-850.f,Z+530.f), FVector(1.3f,1.3f,0.35f), FRotator::ZeroRotator, FLinearColor(0.55f,0.34f,0.08f));
        }
        if (I%7==3)
        {
            AddBlock(FVector(X+80.f,0.f,Z+95.f), FVector(0.55f,2.0f,0.48f), FRotator(0.f,0.f,9.f), FLinearColor(0.20f,0.07f,0.035f), true);
            AddBlock(FVector(X+80.f,0.f,Z+190.f), FVector(0.4f,2.4f,0.45f), FRotator(0.f,0.f,-7.f), FLinearColor(0.25f,0.09f,0.04f), true);
        }
    }
    const float EndX = 1500.f + StairCount*StepLength;
    const float EndZ = -120.f - StairCount*StepDrop;
    AddBlock(FVector(EndX+700.f,0.f,EndZ-250.f), FVector(4.0f,13.f,0.55f), FRotator(-8.f,0.f,0.f), FLinearColor(0.45f,0.02f,0.04f));
    AddBlock(FVector(EndX+2200.f,0.f,EndZ-420.f), FVector(9.f,15.f,0.75f), FRotator::ZeroRotator, FLinearColor(0.12f,0.10f,0.14f));
    AddBlock(FVector(EndX+2700.f,-900.f,EndZ-120.f), FVector(0.7f,0.7f,5.f), FRotator::ZeroRotator, FLinearColor(0.08f,0.07f,0.09f));
    AddBlock(FVector(EndX+2700.f,900.f,EndZ-120.f), FVector(0.7f,0.7f,5.f), FRotator::ZeroRotator, FLinearColor(0.08f,0.07f,0.09f));
    AddBlock(FVector(EndX+2700.f,0.f,EndZ+370.f), FVector(0.8f,9.7f,0.6f), FRotator::ZeroRotator, FLinearColor(0.60f,0.34f,0.08f));
}
