#include "ArcaneGameMode.h"
#include "ArcaneCharacter.h"
#include "ArcaneEnemy.h"
#include "ArcaneHUD.h"
#include "ArcaneStatsComponent.h"
#include "GameFramework/PlayerStart.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/PointLight.h"
#include "Engine/StaticMeshActor.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

AArcaneGameMode::AArcaneGameMode()
{
    DefaultPawnClass=AArcaneCharacter::StaticClass(); HUDClass=AArcaneHUD::StaticClass();
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(TEXT("/Engine/BasicShapes/Cube.Cube")); if(Shape.Succeeded()) Cube=Shape.Object;
}
AActor* AArcaneGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    AActor* Start=Super::ChoosePlayerStart_Implementation(Player);
    if(!Start&&bBuildDemoArena){FActorSpawnParameters P; P.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn; Start=GetWorld()->SpawnActor<APlayerStart>(FVector(0,0,120),FRotator::ZeroRotator,P);}
    return Start;
}
void AArcaneGameMode::Block(FVector Pos,FVector Scale,FLinearColor Color)
{
    if(!Cube) return;
    FActorSpawnParameters Params; Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    AStaticMeshActor* A=GetWorld()->SpawnActor<AStaticMeshActor>(Pos,FRotator::ZeroRotator,Params); if(!A)return;
    UStaticMeshComponent* M=A->GetStaticMeshComponent(); M->SetMobility(EComponentMobility::Movable); M->SetStaticMesh(Cube); A->SetActorScale3D(Scale); M->SetCollisionProfileName(TEXT("BlockAll"));
    if(UMaterialInstanceDynamic* Mat=M->CreateDynamicMaterialInstance(0)) Mat->SetVectorParameterValue(TEXT("Color"),Color);
}
void AArcaneGameMode::BuildArena()
{
    Block(FVector(0,0,-50),FVector(100,100,1),FLinearColor(.075f,.09f,.13f));
    for(float Side : {-1.f,1.f})
    {
        Block(FVector(Side*4900,0,150),FVector(1,100,3),FLinearColor(.13f,.15f,.2f));
        Block(FVector(0,Side*4900,150),FVector(100,1,3),FLinearColor(.13f,.15f,.2f));
        for(int I=0;I<4;++I) Block(FVector(-1600+I*1050,Side*2450,250),FVector(2.2f,2.2f,5),FLinearColor(.2f,.24f,.3f));
    }
    for(int I=0;I<3;++I) Block(FVector(3400,(-1+I)*1100+1700,45+I*10),FVector(2.7f,2.7f,.9f+I*.2f),FLinearColor(.24f,.2f,.28f));
    FActorSpawnParameters P; P.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    if(ADirectionalLight* Sun=GetWorld()->SpawnActor<ADirectionalLight>(FVector(0,0,1600),FRotator(-50,-35,0),P))
    { auto* L=Sun->FindComponentByClass<UDirectionalLightComponent>(); if(L){L->SetMobility(EComponentMobility::Movable); L->SetIntensity(4); L->SetLightColor(FLinearColor(.78f,.85f,1));} }
    if(ASkyLight* Sky=GetWorld()->SpawnActor<ASkyLight>(FVector(0,0,300),FRotator::ZeroRotator,P))
    {auto* L=Sky->GetLightComponent(); if(L){L->SetMobility(EComponentMobility::Movable); L->SetIntensity(.5f);}}
    const FVector Lights[]={FVector(0,-1800,250),FVector(0,1800,250),FVector(2800,0,350),FVector(-2800,0,350)};
    for(int I=0;I<4;++I) if(APointLight* Lamp=GetWorld()->SpawnActor<APointLight>(Lights[I],FRotator::ZeroRotator,P))
    {auto* L=Lamp->FindComponentByClass<UPointLightComponent>(); if(L){L->SetMobility(EComponentMobility::Movable); L->SetIntensity(10000); L->SetAttenuationRadius(1900); L->SetLightColor(I%2?FLinearColor(.55f,.14f,1):FLinearColor(.12f,.5f,1)); L->SetCastShadows(false);}}
    const FVector SpawnPoints[]={FVector(1050,0,85),FVector(1750,900,85),FVector(1750,-900,85),FVector(-1500,1350,85),FVector(-1500,-1350,85)};
    const TCHAR* Names[]={TEXT("Fire Wolf"),TEXT("Frost Wolf"),TEXT("Flame Goblin"),TEXT("Lightning Elemental"),TEXT("Ice Golem")};
    const EArcaneElement Elements[]={EArcaneElement::Fire,EArcaneElement::Ice,EArcaneElement::Fire,EArcaneElement::Lightning,EArcaneElement::Ice};
    for(int I=0;I<5;++I)
    {
        const FTransform T(FRotator(0,180,0),SpawnPoints[I]);
        if(AArcaneEnemy* Enemy=GetWorld()->SpawnActorDeferred<AArcaneEnemy>(AArcaneEnemy::StaticClass(),T,nullptr,nullptr,ESpawnActorCollisionHandlingMethod::AlwaysSpawn))
        {Enemy->DisplayName=Names[I]; Enemy->Element=Elements[I]; Enemy->MonsterLevel=I==4?3:1; if(I==4)Enemy->Rank=EArcaneMonsterRank::Elite; UGameplayStatics::FinishSpawningActor(Enemy,T);}
    }
    GetWorld()->SpawnActor<AArcaneBoss>(FVector(3650,0,145),FRotator(0,180,0),P);
}
void AArcaneGameMode::StartPlay()
{
    if(bBuildDemoArena) BuildArena();
    Super::StartPlay();
    if(bBuildDemoArena) if(AArcaneCharacter* Player=Cast<AArcaneCharacter>(UGameplayStatics::GetPlayerCharacter(this,0)))
    {const FVector Start(0,0,110); Player->SetActorLocation(Start,false,nullptr,ETeleportType::TeleportPhysics); Player->SetCheckpoint(Start); if(APlayerController* PC=Cast<APlayerController>(Player->GetController())) PC->SetControlRotation(FRotator(-5,0,0));}
}
