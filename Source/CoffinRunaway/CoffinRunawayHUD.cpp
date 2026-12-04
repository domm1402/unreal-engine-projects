#include "CoffinRunawayHUD.h"
#include "CoffinPawn.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
void ACoffinRunawayHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas) return;
    const APlayerController* PC = GetOwningPlayerController();
    const ACoffinPawn* Coffin = PC ? Cast<ACoffinPawn>(PC->GetPawn()) : nullptr;
    if (!Coffin) return;
    const float Speed = Coffin->GetVelocity().Size() * 0.036f;
    const FString SpeedLabel = FString::Printf(TEXT("%03.0f KM/H"), Speed);
    const FString LidLabel = Coffin->IsLidClosed() ? TEXT("LID SEALED  /  HEAVY + FAST") : TEXT("LID OPEN  /  AIRBRAKE + LIFT");
    Canvas->SetDrawColor(FColor(8, 5, 12, 215));
    Canvas->DrawTile(28.f, 28.f, 330.f, 112.f, 0.f, 0.f, 1.f, 1.f);
    Canvas->SetDrawColor(FColor(180, 24, 42));
    Canvas->DrawTile(28.f, 28.f, 5.f, 112.f, 0.f, 0.f, 1.f, 1.f);
    Canvas->SetDrawColor(FColor::White);
    Canvas->DrawText(GEngine->GetSmallFont(), TEXT("COFFIN RUNAWAY"), 48.f, 42.f);
    Canvas->DrawText(GEngine->GetLargeFont(), SpeedLabel, 48.f, 64.f);
    Canvas->SetDrawColor(Coffin->IsLidClosed() ? FColor(245,70,55) : FColor(240,190,95));
    Canvas->DrawText(GEngine->GetSmallFont(), LidLabel, 48.f, 112.f);
    Canvas->SetDrawColor(FColor(8,5,12,190));
    Canvas->DrawTile(28.f, Canvas->SizeY-58.f, 520.f, 34.f, 0.f,0.f,1.f,1.f);
    Canvas->SetDrawColor(FColor(235,225,225));
    Canvas->DrawText(GEngine->GetSmallFont(), TEXT("WASD DRIVE / STEER     SPACE LID     SHIFT BRAKE     R RESTART"), 42.f, Canvas->SizeY-49.f);
}
