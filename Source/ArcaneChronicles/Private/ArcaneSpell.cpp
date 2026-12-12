#include "ArcaneSpell.h"
#include "ArcaneStatsComponent.h"
#include "ArcaneRules.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/World.h"
#include "Engine/OverlapResult.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Sound/SoundBase.h"

AArcaneSpell::AArcaneSpell()
{
    PrimaryActorTick.bCanEverTick=true;
    Scene=CreateDefaultSubobject<USceneComponent>(TEXT("Scene")); SetRootComponent(Scene);
    Core=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Core")); Core->SetupAttachment(Scene); Core->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Halo=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Halo")); Halo->SetupAttachment(Scene); Halo->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if(Sphere.Succeeded()) Core->SetStaticMesh(Sphere.Object);
    if(Cylinder.Succeeded()) Halo->SetStaticMesh(Cylinder.Object);
    Core->SetCastShadow(false); Halo->SetCastShadow(false);
    Glow=CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow")); Glow->SetupAttachment(Scene); Glow->SetMobility(EComponentMobility::Movable); Glow->SetCastShadows(false); Glow->SetIntensity(3500); Glow->SetAttenuationRadius(550);
}
void AArcaneSpell::Init(const FArcaneSkillEntry& Entry,FVector Direction,UArcaneStatsComponent* Source)
{
    Data=Entry; TravelDirection=Direction.GetSafeNormal(); SourceStats=Source;
}
void AArcaneSpell::SetupVisuals()
{
    const FLinearColor Color=UArcaneRules::ElementColor(Data.Skill.Element);
    Glow->SetLightColor(Color); Glow->SetAttenuationRadius(FMath::Max(500.f,Data.Skill.Radius*1.5f));
    const bool bArea=Data.Skill.Kind==EArcaneSpellKind::Domain || Data.Skill.Kind==EArcaneSpellKind::Burst;
    Core->SetRelativeScale3D(bArea?FVector(.5f,.5f,.5f):FVector(.45f));
    Halo->SetRelativeScale3D(bArea?FVector(Data.Skill.Radius/50.f,Data.Skill.Radius/50.f,.035f):FVector(.75f,.75f,.055f));
    Halo->SetRelativeLocation(bArea?FVector(0,0,-20):FVector::ZeroVector);
    if(!bArea) Halo->SetRelativeRotation(FRotator(90,0,0));
    for(UStaticMeshComponent* Mesh : {Core.Get(),Halo.Get()})
        if(UMaterialInstanceDynamic* Mat=Mesh->CreateDynamicMaterialInstance(0)) Mat->SetVectorParameterValue(TEXT("Color"),Color);
    if(Data.TravelVFX)
    {
        Core->SetVisibility(false); Halo->SetVisibility(false);
        UNiagaraFunctionLibrary::SpawnSystemAttached(Data.TravelVFX,Scene,NAME_None,FVector::ZeroVector,FRotator::ZeroRotator,EAttachLocation::KeepRelativeOffset,true);
    }
}
void AArcaneSpell::BeginPlay() { Super::BeginPlay(); SetupVisuals(); }
void AArcaneSpell::Impact(const FVector& At)
{
    if(Data.ImpactVFX) UNiagaraFunctionLibrary::SpawnSystemAtLocation(this,Data.ImpactVFX,At);
    if(Data.ImpactSound) UGameplayStatics::PlaySoundAtLocation(this,Data.ImpactSound,At);
}
bool AArcaneSpell::HitTarget(AActor* Target,const FVector& At)
{
    UArcaneStatsComponent* Source=SourceStats.Get();
    if(!IsValid(Source)||!IsValid(Target)||Target==GetOwner()) return false;
    UArcaneStatsComponent* Victim=Target->FindComponentByClass<UArcaneStatsComponent>();
    if(!Victim || !Victim->IsAlive() || Victim->bPlayer==Source->bPlayer) return false;
    const FArcaneHit Hit=Victim->ReceiveHit(Source,Data.Skill);
    if(Hit.Damage>0) Impact(At);
    return true;
}
void AArcaneSpell::Pulse()
{
    const FVector Center=GetActorLocation();
    TArray<FOverlapResult> Overlaps; FCollisionQueryParams Params; Params.AddIgnoredActor(this); if(GetOwner()) Params.AddIgnoredActor(GetOwner());
    GetWorld()->OverlapMultiByObjectType(Overlaps,Center,FQuat::Identity,FCollisionObjectQueryParams(ECC_Pawn),FCollisionShape::MakeSphere(Data.Skill.Radius),Params);
    TSet<AActor*> Seen;
    for(const FOverlapResult& O:Overlaps)
    {
        AActor* Target=O.GetActor(); if(!Target||Seen.Contains(Target)) continue; Seen.Add(Target);
        FHitResult Block; FCollisionQueryParams Sight; Sight.AddIgnoredActor(this); if(GetOwner()) Sight.AddIgnoredActor(GetOwner()); Sight.AddIgnoredActor(Target);
        if(!GetWorld()->LineTraceSingleByChannel(Block,Center,Target->GetActorLocation(),ECC_Visibility,Sight)) HitTarget(Target,Target->GetActorLocation());
    }
}
void AArcaneSpell::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if(!SourceStats.IsValid()) { Destroy(); return; }
    Age+=DeltaSeconds; Core->AddLocalRotation(FRotator(80*DeltaSeconds,120*DeltaSeconds,0));
    Halo->AddLocalRotation(FRotator(0,130*DeltaSeconds,0));
    Glow->SetIntensity(2800+900*FMath::Sin(Age*12));
    const FArcaneSkill& S=Data.Skill;
    if(S.Kind==EArcaneSpellKind::Domain||S.Kind==EArcaneSpellKind::Burst)
    {
        if(Age>=NextPulse && NextPulse<S.Duration)
        {
            Pulse(); NextPulse=S.Kind==EArcaneSpellKind::Burst?S.Duration:NextPulse+FMath::Max(.1f,S.TickInterval);
        }
        if(Age>=S.Duration) Destroy();
        return;
    }
    const float Step=FMath::Min(S.Range-Traveled,FMath::Max(0.f,S.Speed*DeltaSeconds));
    if(Step<=0) { Destroy(); return; }
    const FVector Start=GetActorLocation(),End=Start+TravelDirection*Step;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(ArcaneProjectile),false,this); if(GetOwner()) Params.AddIgnoredActor(GetOwner());
    FHitResult Wall; FCollisionObjectQueryParams WorldObjects; WorldObjects.AddObjectTypesToQuery(ECC_WorldStatic); WorldObjects.AddObjectTypesToQuery(ECC_WorldDynamic);
    const float Radius=FMath::Max(5.f,S.Radius*.45f);
    const bool bWall=GetWorld()->SweepSingleByObjectType(Wall,Start,End,FQuat::Identity,WorldObjects,FCollisionShape::MakeSphere(Radius),Params);
    const FVector Stop=bWall?Wall.Location:End;
    TArray<FHitResult> Hits;
    GetWorld()->SweepMultiByObjectType(Hits,Start,Stop,FQuat::Identity,FCollisionObjectQueryParams(ECC_Pawn),FCollisionShape::MakeSphere(Radius),Params);
    Hits.Sort([](const FHitResult& A,const FHitResult& B){return A.Time<B.Time;});
    for(const FHitResult& H:Hits)
    {
        AActor* Actor=H.GetActor(); const TWeakObjectPtr<AActor> Key(Actor);
        if(!Actor||HitActors.Contains(Key)) continue;
        if(HitTarget(Actor,H.ImpactPoint)) { HitActors.Add(Key); if(S.Kind==EArcaneSpellKind::Projectile) { Destroy(); return; } }
    }
    if(bWall) { Impact(Wall.ImpactPoint); Destroy(); return; }
    SetActorLocation(End); Traveled+=Step;
    if(Traveled>=S.Range) Destroy();
}
