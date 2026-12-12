#pragma once
#include "CoreMinimal.h"
#include "ArcaneTypes.generated.h"

UENUM(BlueprintType)
enum class EArcaneElement : uint8 { Fire, Ice, Wooden, Water, Lightning, Wind, Earth, Light, Darkness, None };
UENUM(BlueprintType)
enum class EArcaneClass : uint8 { Fighter, Assassin, Mage, Swordsman, Archer };
UENUM(BlueprintType)
enum class EArcaneRarity : uint8 { Common, Uncommon, Rare, Epic, Legendary, Mythic };
UENUM(BlueprintType)
enum class EArcaneWeaponType : uint8 { Sword, Greatsword, DualDaggers, Spear, Axe, Hammer, Bow, Staff, Wand, Dagger, Shield, Katana, Rapier };
UENUM(BlueprintType)
enum class EArcaneSpellKind : uint8 { Projectile, Wave, Domain, Burst };
UENUM(BlueprintType)
enum class EArcaneAttribute : uint8 { STR, AGI, INT, VIT, DEX, WIS };

USTRUCT(BlueprintType)
struct FArcaneAttributes
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 STR = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 AGI = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 INT = 10;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 VIT = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 DEX = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 WIS = 8;
};

USTRUCT(BlueprintType)
struct FArcaneWeapon
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName Name = TEXT("Apprentice Staff");
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EArcaneWeaponType Type = EArcaneWeaponType::Staff;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EArcaneRarity Rarity = EArcaneRarity::Common;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EArcaneElement Element = EArcaneElement::None;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float ATK = 8.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float MATK = 15.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float AttackRange = 2200.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float AttackSpeed = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 RequiredTECH = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 RequiredLevel = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bRestrictClass = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EArcaneClass RequiredClass = EArcaneClass::Mage;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Enhancement = 0;
};

USTRUCT(BlueprintType)
struct FArcaneCombatStats
{
    GENERATED_BODY()
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float MaxHP = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float MaxMP = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float ATK = 10.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float MATK = 20.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float DEF = 10.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float MDEF = 10.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float CritRate = .05f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float CritDMG = 1.5f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float PEN = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float CDR = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float MPRegen = 4.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float MS = 500.f;
};

USTRUCT(BlueprintType)
struct FArcaneSkill
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName Name = TEXT("Arcane Bolt");
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EArcaneElement Element = EArcaneElement::Fire;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EArcaneSpellKind Kind = EArcaneSpellKind::Projectile;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float BaseDamage = 10.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float Scaling = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float MPCost = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float ResourceCost = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float Cooldown = .5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float Range = 2200.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float Radius = 80.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float Speed = 1600.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float Duration = 0.65f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float TickInterval = .75f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bMagical = true;
};

USTRUCT(BlueprintType)
struct FArcaneHit
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly) float Damage = 0.f;
    UPROPERTY(BlueprintReadOnly) bool bCritical = false;
    UPROPERTY(BlueprintReadOnly) bool bKilled = false;
    UPROPERTY(BlueprintReadOnly) FString Reaction;
    UPROPERTY(BlueprintReadOnly) int32 ReactionTier = 0;
};
