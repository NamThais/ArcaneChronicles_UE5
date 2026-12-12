#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ArcaneTypes.h"
#include "ArcaneSkillSet.generated.h"
class UNiagaraSystem;
class UAnimMontage;
class USoundBase;

USTRUCT(BlueprintType)
struct FArcaneSkillEntry
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Slot=0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FArcaneSkill Skill;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UNiagaraSystem> CastVFX=nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UNiagaraSystem> TravelVFX=nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UNiagaraSystem> ImpactVFX=nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UAnimMontage> Montage=nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<USoundBase> CastSound=nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<USoundBase> ImpactSound=nullptr;
};

UCLASS(BlueprintType)
class ARCANECHRONICLES_API UArcaneSkillSet : public UDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FArcaneSkillEntry> Entries;
    const FArcaneSkillEntry* Find(EArcaneElement Element,int32 Slot) const
    {
        return Entries.FindByPredicate([=](const FArcaneSkillEntry& E){return E.Slot==Slot && E.Skill.Element==Element;});
    }
};
