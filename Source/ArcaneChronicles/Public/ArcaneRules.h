#pragma once
#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ArcaneTypes.h"
#include "ArcaneRules.generated.h"

UCLASS()
class ARCANECHRONICLES_API UArcaneRules : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    static uint16 ElementBit(EArcaneElement Element);
    static int32 CountBits(uint16 Mask);
    static FString ReactionName(uint16 Mask);
    static FArcaneSkill Skill(EArcaneElement Element, int32 Slot);
    static FArcaneCombatStats Calculate(const FArcaneAttributes& A, const FArcaneWeapon& W, int32 Level);
    static float CalculateDamage(float Power, float Base, float Scaling, float Defense, float Pen, float Resist, float ElementBonus, bool bCrit, float CritMult);
    UFUNCTION(BlueprintPure, Category="Arcane|Element") static FLinearColor ElementColor(EArcaneElement Element);
    UFUNCTION(BlueprintPure, Category="Arcane|Element") static FString ElementName(EArcaneElement Element);
    UFUNCTION(BlueprintPure, Category="Arcane|Class") static FString ResourceName(EArcaneClass Class);
    UFUNCTION(BlueprintPure, Category="Arcane|Element") static FString FindReaction(const TArray<EArcaneElement>& Elements);
};
