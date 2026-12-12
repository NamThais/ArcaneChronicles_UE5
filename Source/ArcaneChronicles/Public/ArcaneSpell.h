#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcaneSkillSet.h"
#include "ArcaneSpell.generated.h"
class UStaticMeshComponent;
class UPointLightComponent;
class UArcaneStatsComponent;

UCLASS()
class ARCANECHRONICLES_API AArcaneSpell : public AActor
{
    GENERATED_BODY()
public:
    AArcaneSpell();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    void Init(const FArcaneSkillEntry& Entry,FVector Direction,UArcaneStatsComponent* Source);
private:
    UPROPERTY() TObjectPtr<USceneComponent> Scene;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Core;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Halo;
    UPROPERTY() TObjectPtr<UPointLightComponent> Glow;
    UPROPERTY() FArcaneSkillEntry Data;
    TWeakObjectPtr<UArcaneStatsComponent> SourceStats;
    FVector TravelDirection=FVector::ForwardVector;
    float Age=0, Traveled=0, NextPulse=0;
    TSet<TWeakObjectPtr<AActor>> HitActors;
    bool HitTarget(AActor* Target,const FVector& At);
    void Pulse();
    void Impact(const FVector& At);
    void SetupVisuals();
};
