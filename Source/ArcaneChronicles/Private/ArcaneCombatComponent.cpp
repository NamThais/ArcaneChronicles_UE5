#include "ArcaneCombatComponent.h"
#include "ArcaneCharacter.h"
#include "ArcaneRules.h"
#include "ArcaneSpell.h"
#include "ArcaneStatsComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Engine/OverlapResult.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Animation/AnimMontage.h"
#include "Sound/SoundBase.h"

UArcaneCombatComponent::UArcaneCombatComponent() { PrimaryComponentTick.bCanEverTick=false; }
void UArcaneCombatComponent::SelectElement(EArcaneElement NewElement)
{
    if(UArcaneRules::ElementBit(NewElement)) Element=NewElement;
}
FArcaneSkillEntry UArcaneCombatComponent::ResolveSkill(int32 Slot) const
{
    if(SkillSet) if(const FArcaneSkillEntry* Entry=SkillSet->Find(Element,Slot)) return *Entry;
    FArcaneSkillEntry Entry; Entry.Slot=Slot; Entry.Skill=UArcaneRules::Skill(Element,Slot); return Entry;
}
FArcaneSkill UArcaneCombatComponent::GetSkill(int32 Slot) const { return ResolveSkill(Slot).Skill; }
float UArcaneCombatComponent::CooldownLeft(int32 Slot) const
{
    // Shared cooldown by slot, preventing free cooldown resets by cycling elements.
    return GetWorld()?FMath::Max(0.f,ReadyAt.FindRef(Slot)-static_cast<float>(GetWorld()->GetTimeSeconds())):0.f;
}
bool UArcaneCombatComponent::ValidTarget(AActor* Target) const
{
    if(!IsValid(Target)||Target==GetOwner()||FVector::DistSquared(Target->GetActorLocation(),GetOwner()->GetActorLocation())>FMath::Square(2500.f)) return false;
    const UArcaneStatsComponent* Stats=Target->FindComponentByClass<UArcaneStatsComponent>();
    if(!Stats||Stats->bPlayer||!Stats->IsAlive()) return false;
    FHitResult Hit; FCollisionQueryParams Params; Params.AddIgnoredActor(GetOwner()); Params.AddIgnoredActor(Target);
    return !GetWorld()->LineTraceSingleByChannel(Hit,GetOwner()->GetActorLocation(),Target->GetActorLocation(),ECC_Visibility,Params);
}
void UArcaneCombatComponent::ToggleLock()
{
    if(LockedTarget) { ClearLock(); return; }
    TArray<FOverlapResult> Hits; FCollisionQueryParams Params; Params.AddIgnoredActor(GetOwner());
    const FVector Origin=GetOwner()->GetActorLocation();
    GetWorld()->OverlapMultiByObjectType(Hits,Origin,FQuat::Identity,FCollisionObjectQueryParams(ECC_Pawn),FCollisionShape::MakeSphere(2500),Params);
    const APawn* Pawn=::Cast<APawn>(GetOwner());
    const FVector Forward=Pawn&&Pawn->GetController()?Pawn->GetController()->GetControlRotation().Vector():GetOwner()->GetActorForwardVector();
    float Best=TNumericLimits<float>::Max();
    for(const FOverlapResult& H:Hits)
    {
        AActor* Candidate=H.GetActor(); if(!ValidTarget(Candidate)) continue;
        const FVector Delta=Candidate->GetActorLocation()-Origin;
        const float Dot=FVector::DotProduct(Forward,Delta.GetSafeNormal());
        if(Dot<-.1f) continue;
        const float Score=Delta.Size()+(1.f-Dot)*700.f;
        if(Score<Best) { Best=Score; LockedTarget=Candidate; }
    }
}
void UArcaneCombatComponent::UpdateLock(float DeltaTime)
{
    if(!LockedTarget) return;
    if(!ValidTarget(LockedTarget)) { ClearLock(); return; }
    if(APawn* Pawn=::Cast<APawn>(GetOwner())) if(AController* Controller=Pawn->GetController())
    {
        const FVector Pivot=Pawn->GetActorLocation()+FVector(0,0,35);
        const FRotator Want=(LockedTarget->GetActorLocation()-Pivot).Rotation();
        Controller->SetControlRotation(FMath::RInterpTo(Controller->GetControlRotation(),Want,DeltaTime,10));
    }
}
FVector UArcaneCombatComponent::AimPoint(float Range) const
{
    const FVector Origin=GetOwner()->GetActorLocation();
    if(ValidTarget(LockedTarget)) return Origin+(LockedTarget->GetActorLocation()-Origin).GetClampedToMaxSize(Range);
    FVector Start=Origin+FVector(0,0,40); FRotator Rot=GetOwner()->GetActorRotation();
    if(const APawn* Pawn=::Cast<APawn>(GetOwner())) if(const AController* Controller=Pawn->GetController()) Controller->GetPlayerViewPoint(Start,Rot);
    FVector End=Start+Rot.Vector()*(Range+500.f);
    FHitResult Hit; FCollisionQueryParams Params; Params.AddIgnoredActor(GetOwner());
    if(GetWorld()->LineTraceSingleByChannel(Hit,Start,End,ECC_Visibility,Params)) End=Hit.ImpactPoint;
    return Origin+(End-Origin).GetClampedToMaxSize(Range);
}
bool UArcaneCombatComponent::Cast(int32 Slot)
{
    if(Slot<-1||Slot>3) return false;
    AArcaneCharacter* Character=::Cast<AArcaneCharacter>(GetOwner());
    if(!Character) return false;
    UArcaneStatsComponent* Stats=Character->Stats;
    const float Time=GetWorld()->GetTimeSeconds();
    if(!Stats->IsAlive()||Stats->IsStaggered()||Time<NextCastAt||CooldownLeft(Slot)>0) return false;
    if(Stats->CharacterClass!=EArcaneClass::Mage) { Stats->Message(TEXT("Only Mage combat is implemented in this prototype")); return false; }
    FArcaneSkillEntry Entry=ResolveSkill(Slot); FArcaneSkill& Skill=Entry.Skill;
    Skill.Range=FMath::Clamp(Skill.Range,100.f,5000.f); Skill.Radius=FMath::Clamp(Skill.Radius,10.f,1200.f); Skill.Duration=FMath::Clamp(Skill.Duration,.1f,20.f);
    if(!Stats->TrySpend(Skill.MPCost,Skill.ResourceCost,0)) { Stats->Message(TEXT("Not enough MP / Arcane Power")); return false; }
    const FVector Aim=AimPoint(Skill.Range);
    const FVector Origin=Character->GetActorLocation();
    FVector Direction=(Aim-(Origin+FVector(0,0,35))).GetSafeNormal();
    if(Direction.IsNearlyZero()) Direction=Character->GetActorForwardVector();
    FVector Start=Origin+FVector(0,0,35)+Direction*75;
    if(Skill.Kind==EArcaneSpellKind::Domain)
    {
        Start=Aim;
        FHitResult Ground; FCollisionQueryParams Params; Params.AddIgnoredActor(Character);
        if(GetWorld()->LineTraceSingleByObjectType(Ground,Aim+FVector(0,0,150),Aim-FVector(0,0,2000),FCollisionObjectQueryParams(ECC_WorldStatic),Params)) Start=Ground.ImpactPoint+FVector(0,0,65);
    }
    else if(Skill.Kind==EArcaneSpellKind::Burst) Start=Origin;
    const FRotator SpellRotation=(Skill.Kind==EArcaneSpellKind::Domain || Skill.Kind==EArcaneSpellKind::Burst)?FRotator(0,Direction.Rotation().Yaw,0):Direction.Rotation();
    const FTransform Transform(SpellRotation,Start);
    AArcaneSpell* Spell=GetWorld()->SpawnActorDeferred<AArcaneSpell>(AArcaneSpell::StaticClass(),Transform,Character,Character,ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
    if(!Spell)
    {
        Stats->MP=FMath::Min(Stats->Combat.MaxMP,Stats->MP+FMath::Max(0.f,Skill.MPCost));
        Stats->ClassResource=FMath::Min(100.f,Stats->ClassResource+FMath::Max(0.f,Skill.ResourceCost)); Stats->OnChanged.Broadcast(); return false;
    }
    Spell->Init(Entry,Direction,Stats); UGameplayStatics::FinishSpawningActor(Spell,Transform);
    ReadyAt.Add(Slot,Time+FMath::Max(.05f,Skill.Cooldown)*(1.f-Stats->Combat.CDR)); NextCastAt=Time+.24f;
    if(Entry.Montage) Character->PlayAnimMontage(Entry.Montage);
    if(Entry.CastVFX) UNiagaraFunctionLibrary::SpawnSystemAtLocation(this,Entry.CastVFX,Origin,Direction.Rotation());
    if(Entry.CastSound) UGameplayStatics::PlaySoundAtLocation(this,Entry.CastSound,Origin);
    if(Slot==3) if(APlayerController* PC=::Cast<APlayerController>(Character->GetController())) if(Character->UltimateShake) PC->ClientStartCameraShake(Character->UltimateShake);
    return true;
}
