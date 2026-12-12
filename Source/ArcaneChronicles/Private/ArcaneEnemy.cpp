#include "ArcaneEnemy.h"
#include "ArcaneCharacter.h"
#include "ArcaneStatsComponent.h"
#include "ArcaneRules.h"
#include "AIController.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/TextRenderComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"

AArcaneEnemy::AArcaneEnemy()
{
    PrimaryActorTick.bCanEverTick=true; AutoPossessAI=EAutoPossessAI::PlacedInWorldOrSpawned; AIControllerClass=AAIController::StaticClass();
    GetCapsuleComponent()->InitCapsuleSize(42,80); GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility,ECR_Block);
    bUseControllerRotationYaw=false; GetCharacterMovement()->bOrientRotationToMovement=true; GetCharacterMovement()->RotationRate=FRotator(0,500,0); GetCharacterMovement()->bRunPhysicsWithNoController=true;
    Stats=CreateDefaultSubobject<UArcaneStatsComponent>(TEXT("Stats"));
    Body=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body")); Body->SetupAttachment(RootComponent); Body->SetRelativeLocation(FVector(0,0,-25)); Body->SetRelativeScale3D(FVector(.8f,.8f,1.05f));
    Head=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head")); Head->SetupAttachment(RootComponent); Head->SetRelativeLocation(FVector(12,0,40)); Head->SetRelativeScale3D(FVector(.58f));
    Telegraph=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Telegraph")); Telegraph->SetupAttachment(RootComponent); Telegraph->SetCastShadow(false); Telegraph->SetVisibility(false);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if(Cube.Succeeded()) Body->SetStaticMesh(Cube.Object); if(Sphere.Succeeded()) Head->SetStaticMesh(Sphere.Object); if(Cylinder.Succeeded()) Telegraph->SetStaticMesh(Cylinder.Object);
    for(UStaticMeshComponent* M : {Body.Get(),Head.Get(),Telegraph.Get()}) M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Label=CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label")); Label->SetupAttachment(RootComponent); Label->SetRelativeLocation(FVector(0,0,110)); Label->SetHorizontalAlignment(EHTA_Center); Label->SetWorldSize(21); Label->SetTextRenderColor(FColor::White);
}
void AArcaneEnemy::BeginPlay()
{
    Super::BeginPlay(); Home=GetActorLocation(); PatrolDestination=Home;
    const float Growth=FMath::Pow(1.09f,static_cast<float>(FMath::Max(0,MonsterLevel-1)));
    const float RankMult=Rank==EArcaneMonsterRank::Elite?1.35f:Rank==EArcaneMonsterRank::Advanced?1.7f:Rank==EArcaneMonsterRank::Rare?1.5f:1.f;
    Stats->ConfigureEnemy(MonsterLevel,BaseHealth*Growth*RankMult,BaseAttack*Growth,12+MonsterLevel*2);
    Stats->ElementalResistance.Add(Element,.2f);
    Stats->XPReward=FMath::RoundToInt(35*Growth*RankMult); Stats->GoldReward=FMath::RoundToInt(12*RankMult); Stats->CoreReward=Rank==EArcaneMonsterRank::Normal?2:4;
    if(IsBoss()){Stats->XPReward=200; Stats->GoldReward=100; Stats->CoreReward=12;}
    const FLinearColor Color=UArcaneRules::ElementColor(Element);
    if(GetMesh()->GetSkeletalMeshAsset()){Body->SetVisibility(false); Head->SetVisibility(false);}
    for(UStaticMeshComponent* M : {Body.Get(),Head.Get()}) if(UMaterialInstanceDynamic* Mat=M->CreateDynamicMaterialInstance(0)) Mat->SetVectorParameterValue(TEXT("Color"),Color);
    if(UMaterialInstanceDynamic* Mat=Telegraph->CreateDynamicMaterialInstance(0)) Mat->SetVectorParameterValue(TEXT("Color"),FLinearColor(1,.12f,.015f));
    Telegraph->SetRelativeLocation(FVector(0,0,-GetCapsuleComponent()->GetScaledCapsuleHalfHeight()+5));
    RefreshLabel();
}
bool AArcaneEnemy::HasSight(AActor* Target) const
{
    if(!IsValid(Target)) return false;
    FHitResult Hit; FCollisionQueryParams P; P.AddIgnoredActor(this); P.AddIgnoredActor(Target);
    return !GetWorld()->LineTraceSingleByChannel(Hit,GetActorLocation(),Target->GetActorLocation(),ECC_Visibility,P);
}
void AArcaneEnemy::MoveToward(const FVector& Point)
{
    AddMovementInput((Point-GetActorLocation()).GetSafeNormal2D());
}
void AArcaneEnemy::CancelAttack(){ bWindup=false; Telegraph->SetVisibility(false); }
void AArcaneEnemy::BeginAttack(AArcaneCharacter* Player,float Now)
{
    bWindup=true; StrikeAt=Now+AttackWindup(); TelegraphRadius=CurrentAttackRadius();
    GetCharacterMovement()->StopMovementImmediately();
    SetActorRotation((Player->GetActorLocation()-GetActorLocation()).GetSafeNormal2D().Rotation());
    Telegraph->SetRelativeScale3D(FVector(TelegraphRadius/50.f,TelegraphRadius/50.f,.035f)); Telegraph->SetVisibility(true);
}
void AArcaneEnemy::ExecuteAttack(AArcaneCharacter* Player,float Now)
{
    CancelAttack(); ReadyAt=Now+AttackCooldown();
    if(!IsValid(Player)||!Player->Stats->IsAlive()||!HasSight(Player)||FVector::Dist2D(Player->GetActorLocation(),GetActorLocation())>TelegraphRadius+Player->GetCapsuleComponent()->GetScaledCapsuleRadius()||FMath::Abs(Player->GetActorLocation().Z-GetActorLocation().Z)>160) return;
    FArcaneSkill Skill; Skill.Element=Element; Skill.BaseDamage=8; Skill.Scaling=AttackScaling(); Skill.bMagical=IsBoss();
    Player->Stats->ReceiveHit(Stats,Skill);
}
void AArcaneEnemy::RefreshLabel()
{
    Label->SetText(FText::FromString(FString::Printf(TEXT("%s  Lv.%d\n%.0f / %.0f"),*DisplayName,MonsterLevel,Stats->HP,Stats->Combat.MaxHP)));
}
void AArcaneEnemy::Tick(float DT)
{
    Super::Tick(DT); const float T=GetWorld()->GetTimeSeconds();
    AArcaneCharacter* Player=Cast<AArcaneCharacter>(UGameplayStatics::GetPlayerCharacter(this,0));
    if(!Stats->IsAlive())
    {
        if(State!=EArcaneMonsterState::Death)
        {
            State=EArcaneMonsterState::Death; CancelAttack(); GetCharacterMovement()->StopMovementImmediately(); GetCharacterMovement()->DisableMovement(); SetActorEnableCollision(false); SetActorHiddenInGame(true); RespawnAt=T+RespawnSeconds;
        }
        if(bRespawn&&T>=RespawnAt&&(!IsValid(Player)||FVector::DistSquared2D(Player->GetActorLocation(),Home)>FMath::Square(450.f)))
        {
            SetActorLocation(Home,false,nullptr,ETeleportType::TeleportPhysics); Stats->ResetVitals(); SetActorEnableCollision(true); SetActorHiddenInGame(false); GetCharacterMovement()->SetMovementMode(MOVE_Walking); State=EArcaneMonsterState::Idle; ReadyAt=T+1; RefreshLabel();
        }
        return;
    }
    if(T>=NextLabelAt){RefreshLabel(); NextLabelAt=T+.2f;}
    if(APlayerController* PC=UGameplayStatics::GetPlayerController(this,0)) {FVector Cam; FRotator Rot; PC->GetPlayerViewPoint(Cam,Rot); Label->SetWorldRotation((Cam-Label->GetComponentLocation()).Rotation());}
    if(Stats->IsStaggered()){CancelAttack(); GetCharacterMovement()->StopMovementImmediately(); ReadyAt=FMath::Max(ReadyAt,T+.2f); return;}
    GetCharacterMovement()->MaxWalkSpeed=Stats->Combat.MS*Stats->MoveMultiplier();
    const bool bAlerted=State==EArcaneMonsterState::Chase||State==EArcaneMonsterState::Combat||State==EArcaneMonsterState::Detect;
    const bool bPlayerAlive=IsValid(Player)&&Player->Stats->IsAlive();
    if(State==EArcaneMonsterState::Return||FVector::Dist2D(GetActorLocation(),Home)>LeashRange||(!bPlayerAlive&&bAlerted))
    {
        CancelAttack(); State=EArcaneMonsterState::Return;
        if(FVector::Dist2D(Home,GetActorLocation())<100){State=EArcaneMonsterState::Idle; GetCharacterMovement()->StopMovementImmediately(); Stats->ResetVitals(); ReadyAt=T+1;}
        else MoveToward(Home);
        return;
    }
    if(!bPlayerAlive) return;
    const float Dist=FVector::Dist2D(Player->GetActorLocation(),GetActorLocation());
    if((bAlerted&&Dist<=LeashRange)||(!bAlerted&&Dist<=AggroRange&&HasSight(Player)))
    {
        if(bWindup){if(T>=StrikeAt)ExecuteAttack(Player,T); return;}
        if(Dist<=CurrentAttackRadius()&&HasSight(Player))
        { State=EArcaneMonsterState::Combat; GetCharacterMovement()->StopMovementImmediately(); if(T>=ReadyAt) BeginAttack(Player,T); }
        else {State=EArcaneMonsterState::Chase; MoveToward(Player->GetActorLocation());}
        return;
    }
    if(bAlerted){CancelAttack(); State=EArcaneMonsterState::Return; return;}
    if(T>=NextPatrolAt){PatrolDestination=Home+FVector(FMath::FRandRange(-200.f,200.f),FMath::FRandRange(-200.f,200.f),0); NextPatrolAt=T+FMath::FRandRange(2.f,4.f);}
    if(FVector::Dist2D(PatrolDestination,GetActorLocation())>45){State=EArcaneMonsterState::Patrol; MoveToward(PatrolDestination);} else State=EArcaneMonsterState::Idle;
}
AArcaneBoss::AArcaneBoss()
{
    DisplayName=TEXT("Ignis, The Flame Sovereign"); MonsterLevel=5; BaseHealth=1050; BaseAttack=32; AggroRange=950; LeashRange=2300; AttackRange=260; bRespawn=false;
    GetCapsuleComponent()->InitCapsuleSize(72,140); Body->SetRelativeScale3D(FVector(1.25f,1.25f,1.75f)); Head->SetRelativeLocation(FVector(10,0,90)); Head->SetRelativeScale3D(FVector(.8f)); Label->SetRelativeLocation(FVector(0,0,168));
}
int32 AArcaneBoss::GetPhase() const{return Stats&&Stats->HP<=Stats->Combat.MaxHP*.5f?2:1;}
float AArcaneBoss::CurrentAttackRadius() const{return GetPhase()==2?420.f:AttackRange;}
float AArcaneBoss::AttackWindup() const{return GetPhase()==2?1.05f:1.25f;}
float AArcaneBoss::AttackCooldown() const{return GetPhase()==2?1.5f:2.4f;}
float AArcaneBoss::AttackScaling() const{return GetPhase()==2?1.5f:1.15f;}
