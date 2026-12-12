#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ArcaneSkillSet.h"
#include "ArcaneCombatComponent.generated.h"
class UArcaneStatsComponent;

UCLASS(ClassGroup=(Arcane), meta=(BlueprintSpawnableComponent))
class ARCANECHRONICLES_API UArcaneCombatComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UArcaneCombatComponent();
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") TObjectPtr<UArcaneSkillSet> SkillSet;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") EArcaneElement Element=EArcaneElement::Fire;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") TObjectPtr<AActor> LockedTarget;
    UFUNCTION(BlueprintCallable, Category="Arcane") void SelectElement(EArcaneElement NewElement);
    UFUNCTION(BlueprintCallable, Category="Arcane") bool Cast(int32 Slot);
    UFUNCTION(BlueprintCallable, Category="Arcane") void ToggleLock();
    UFUNCTION(BlueprintPure, Category="Arcane") float CooldownLeft(int32 Slot) const;
    UFUNCTION(BlueprintPure, Category="Arcane") FArcaneSkill GetSkill(int32 Slot) const;
    void ClearLock() { LockedTarget=nullptr; }
    void ResetCooldowns() { ReadyAt.Reset(); NextCastAt=0; }
    void UpdateLock(float DeltaTime);
private:
    TMap<int32,float> ReadyAt;
    float NextCastAt=0;
    FArcaneSkillEntry ResolveSkill(int32 Slot) const;
    FVector AimPoint(float Range) const;
    bool ValidTarget(AActor* Target) const;
};
