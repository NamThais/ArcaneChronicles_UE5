#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "ArcaneCharacter.generated.h"
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UArcaneStatsComponent;
class UArcaneCombatComponent;
class UStaticMeshComponent;
class UCameraShakeBase;

UCLASS()
class ARCANECHRONICLES_API AArcaneCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AArcaneCharacter();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void PawnClientRestart() override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") TObjectPtr<UArcaneStatsComponent> Stats;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Arcane") TObjectPtr<UArcaneCombatComponent> Combat;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<USpringArmComponent> Arm;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera") TSubclassOf<UCameraShakeBase> UltimateShake;
    UFUNCTION(BlueprintCallable, Category="Arcane") void SaveProgress();
    UFUNCTION(BlueprintCallable, Category="Arcane") void LoadProgress();
    void SetCheckpoint(const FVector& P) { Checkpoint=P; }
private:
    UPROPERTY() TObjectPtr<UInputMappingContext> InputContext;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Body;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Head;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Staff;
    FVector Checkpoint=FVector(0,0,110);
    bool bWalk=false, bSprint=false, bFirstPerson=false, bAirDashUsed=false, bDead=false;
    float DodgeReadyAt=0, RespawnAt=0, CameraDistance=420;
    void Move(float Forward,float Right);
    void Forward(){Move(1,0);} void Back(){Move(-1,0);} void Left(){Move(0,-1);} void Right(){Move(0,1);}
    void Turn(const FInputActionValue& Value); void Look(const FInputActionValue& Value); void Zoom(const FInputActionValue& Value);
    void StartWalk(){bWalk=true;} void StopWalk(){bWalk=false;}
    void StartSprint(){bSprint=true;} void StopSprint(){bSprint=false;}
    void StartJump(); void EndJump(){StopJumping();}
    void Dodge(); void ToggleView(); void ToggleLock();
    void Basic(); void SkillQ(); void SkillE(); void SkillR(); void SkillF();
    void Element1(); void Element2(); void Element3(); void Element4(); void Element5(); void Element6(); void Element7(); void Element8(); void Element9();
    void Upgrade(); void AllocateINT(); void AllocateVIT(); void AllocateWIS();
};
