#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ArcaneTypes.h"
#include "ArcaneStatsComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FArcaneStatsChanged);

UCLASS(ClassGroup=(Arcane), meta=(BlueprintSpawnableComponent))
class ARCANECHRONICLES_API UArcaneStatsComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UArcaneStatsComponent();
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Arcane") bool bPlayer = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") EArcaneClass CharacterClass = EArcaneClass::Mage;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") FArcaneAttributes Attributes;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Arcane") FArcaneWeapon Weapon;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") FArcaneCombatStats Combat;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") TMap<EArcaneElement,float> ElementalResistance;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") TMap<EArcaneElement,float> ElementalBonus;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") int32 Level=1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") int32 XP=0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") int32 Gold=0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") int32 MonsterCores=0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") int32 AttributePoints=0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") int32 TECH=5;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") TMap<EArcaneWeaponType,int32> MasteryXP;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") float HP=100;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") float MP=100;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") float Stamina=100;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") float ClassResource=0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") float MaxStamina=100;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") int32 XPReward=35;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") int32 GoldReward=10;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") int32 CoreReward=2;
    UPROPERTY(BlueprintAssignable, Category="Arcane") FArcaneStatsChanged OnChanged;
    UPROPERTY(BlueprintReadOnly, Category="Arcane") FString LastMessage;
    float LastMessageTime=-100.f;
    UFUNCTION(BlueprintPure, Category="Arcane") bool IsAlive() const { return HP>0; }
    UFUNCTION(BlueprintPure, Category="Arcane") int32 XPToNext() const { return 100+50*(Level-1); }
    UFUNCTION(BlueprintPure, Category="Arcane") bool CanEquip(const FArcaneWeapon& Candidate) const;
    UFUNCTION(BlueprintCallable, Category="Arcane") bool Equip(const FArcaneWeapon& Candidate);
    UFUNCTION(BlueprintCallable, Category="Arcane") bool EnhanceWeapon();
    UFUNCTION(BlueprintCallable, Category="Arcane") bool AllocatePoint(EArcaneAttribute Attribute);
    UFUNCTION(BlueprintCallable, Category="Arcane") void AddXP(int32 Amount);
    UFUNCTION(BlueprintCallable, Category="Arcane") void Recalculate(bool bRefill=false);
    UFUNCTION(BlueprintCallable, Category="Arcane") void ResetVitals();
    UFUNCTION(BlueprintCallable, Category="Arcane") bool TrySpend(float Mana,float Resource,float StaminaCost);
    UFUNCTION(BlueprintCallable, Category="Arcane") FArcaneHit ReceiveHit(UArcaneStatsComponent* Source,const FArcaneSkill& Skill);
    UFUNCTION(BlueprintPure, Category="Arcane") bool IsStaggered() const;
    UFUNCTION(BlueprintPure, Category="Arcane") float MoveMultiplier() const;
    UFUNCTION(BlueprintPure, Category="Arcane") FString ActiveElements() const;
    void SetInvulnerable(float Seconds);
    void Message(const FString& Text);
    void ConfigureEnemy(int32 EnemyLevel,float Health,float Attack,float MagicDefense);
private:
    float Now() const;
    float InvulnerableUntil=0, AuraUntil=0, SlowUntil=0, StaggerUntil=0, BurnUntil=0, NextBurn=0, BurnDPS=0;
    uint16 AuraMask=0;
    TWeakObjectPtr<UArcaneStatsComponent> BurnSource;
    bool ApplyDamage(float Damage,UArcaneStatsComponent* Source);
};
