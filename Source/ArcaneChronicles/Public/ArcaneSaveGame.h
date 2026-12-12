#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ArcaneTypes.h"
#include "ArcaneSaveGame.generated.h"

UCLASS()
class ARCANECHRONICLES_API UArcaneSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame) int32 Schema=1;
    UPROPERTY(SaveGame) int32 Level=1;
    UPROPERTY(SaveGame) int32 XP=0;
    UPROPERTY(SaveGame) int32 Gold=0;
    UPROPERTY(SaveGame) int32 Cores=0;
    UPROPERTY(SaveGame) int32 Points=0;
    UPROPERTY(SaveGame) int32 TECH=5;
    UPROPERTY(SaveGame) FArcaneAttributes Attributes;
    UPROPERTY(SaveGame) FArcaneWeapon Weapon;
    UPROPERTY(SaveGame) TMap<EArcaneWeaponType,int32> MasteryXP;
    UPROPERTY(SaveGame) EArcaneElement Element=EArcaneElement::Fire;
};
