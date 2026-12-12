#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ArcaneGameMode.generated.h"
class UStaticMesh;

UCLASS()
class ARCANECHRONICLES_API AArcaneGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AArcaneGameMode();
    virtual void StartPlay() override;
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Arcane") bool bBuildDemoArena=true;
private:
    UPROPERTY() TObjectPtr<UStaticMesh> Cube;
    void BuildArena();
    void Block(FVector Position,FVector Scale,FLinearColor Color);
};
