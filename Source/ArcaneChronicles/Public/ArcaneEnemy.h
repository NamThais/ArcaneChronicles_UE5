#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ArcaneTypes.h"
#include "ArcaneEnemy.generated.h"
class UArcaneStatsComponent;
class UStaticMeshComponent;
class UTextRenderComponent;
class AArcaneCharacter;

UENUM(BlueprintType)
enum class EArcaneMonsterRank : uint8 { Normal, Elite, Advanced, Rare };
UENUM(BlueprintType)
enum class EArcaneMonsterState : uint8 { Idle, Patrol, Detect, Chase, Combat, Return, Death };

UCLASS()
class ARCANECHRONICLES_API AArcaneEnemy : public ACharacter
{
    GENERATED_BODY()
public:
    AArcaneEnemy();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") TObjectPtr<UArcaneStatsComponent> Stats;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") FString DisplayName=TEXT("Fire Wolf");
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") EArcaneElement Element=EArcaneElement::Fire;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") EArcaneMonsterRank Rank=EArcaneMonsterRank::Normal;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") EArcaneMonsterState State=EArcaneMonsterState::Idle;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") int32 MonsterLevel=1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") float BaseHealth=230;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") float BaseAttack=20;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") float AggroRange=1200;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") float AttackRange=185;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") float LeashRange=2200;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") float RespawnSeconds=12;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Arcane") bool bRespawn=true;
    virtual bool IsBoss() const {return false;}
    virtual int32 GetPhase() const {return 1;}
protected:
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Body;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Head;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Telegraph;
    UPROPERTY() TObjectPtr<UTextRenderComponent> Label;
    virtual float CurrentAttackRadius() const {return AttackRange;}
    virtual float AttackWindup() const {return .75f;}
    virtual float AttackCooldown() const {return 1.9f;}
    virtual float AttackScaling() const {return 1.f;}
    void CancelAttack();
    void RefreshLabel();
private:
    FVector Home, PatrolDestination;
    float StrikeAt=0, ReadyAt=0, RespawnAt=0, NextPatrolAt=0, NextLabelAt=0;
    bool bWindup=false;
    float TelegraphRadius=0;
    bool HasSight(AActor* Target) const;
    void MoveToward(const FVector& Point);
    void BeginAttack(AArcaneCharacter* Player,float Now);
    void ExecuteAttack(AArcaneCharacter* Player,float Now);
};

UCLASS()
class ARCANECHRONICLES_API AArcaneBoss : public AArcaneEnemy
{
    GENERATED_BODY()
public:
    AArcaneBoss();
    virtual bool IsBoss() const override {return true;}
    virtual int32 GetPhase() const override;
protected:
    virtual float CurrentAttackRadius() const override;
    virtual float AttackWindup() const override;
    virtual float AttackCooldown() const override;
    virtual float AttackScaling() const override;
};
