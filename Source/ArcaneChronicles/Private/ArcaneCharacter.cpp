#include "ArcaneCharacter.h"
#include "ArcaneStatsComponent.h"
#include "ArcaneCombatComponent.h"
#include "ArcaneSaveGame.h"
#include "ArcaneEnemy.h"
#include "Camera/CameraComponent.h"
#include "Camera/CameraShakeBase.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"

AArcaneCharacter::AArcaneCharacter()
{
    PrimaryActorTick.bCanEverTick=true;
    GetCapsuleComponent()->InitCapsuleSize(34,88); GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility,ECR_Block);
    bUseControllerRotationYaw=false; bUseControllerRotationPitch=false; bUseControllerRotationRoll=false;
    UCharacterMovementComponent* M=GetCharacterMovement(); M->bOrientRotationToMovement=true; M->RotationRate=FRotator(0,600,0); M->JumpZVelocity=600; M->AirControl=.4f;
    JumpMaxCount=2;
    Arm=CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm")); Arm->SetupAttachment(RootComponent); Arm->SetRelativeLocation(FVector(0,0,55)); Arm->TargetArmLength=420;
    Arm->bUsePawnControlRotation=true; Arm->bDoCollisionTest=true; Arm->bEnableCameraLag=true; Arm->CameraLagSpeed=12;
    Camera=CreateDefaultSubobject<UCameraComponent>(TEXT("Camera")); Camera->SetupAttachment(Arm,USpringArmComponent::SocketName); Camera->bUsePawnControlRotation=false;
    Stats=CreateDefaultSubobject<UArcaneStatsComponent>(TEXT("Stats")); Stats->bPlayer=true;
    Combat=CreateDefaultSubobject<UArcaneCombatComponent>(TEXT("Combat"));
    Body=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DemoBody")); Body->SetupAttachment(RootComponent); Body->SetRelativeLocation(FVector(0,0,-20)); Body->SetRelativeScale3D(FVector(.55f,.55f,1.05f));
    Head=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DemoHead")); Head->SetupAttachment(RootComponent); Head->SetRelativeLocation(FVector(0,0,52)); Head->SetRelativeScale3D(FVector(.42f));
    Staff=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DemoStaff")); Staff->SetupAttachment(RootComponent); Staff->SetRelativeLocation(FVector(16,43,-3)); Staff->SetRelativeScale3D(FVector(.08f,.08f,1.65f)); Staff->SetRelativeRotation(FRotator(0,0,12));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if(Cylinder.Succeeded()){Body->SetStaticMesh(Cylinder.Object);Staff->SetStaticMesh(Cylinder.Object);} if(Sphere.Succeeded()) Head->SetStaticMesh(Sphere.Object);
    for(UStaticMeshComponent* Mesh : {Body.Get(),Head.Get(),Staff.Get()}) Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
void AArcaneCharacter::BeginPlay()
{
    Super::BeginPlay(); Checkpoint=GetActorLocation();
    if(GetMesh()->GetSkeletalMeshAsset()) { Body->SetVisibility(false); Head->SetVisibility(false); Staff->SetVisibility(false); }
    else for(UStaticMeshComponent* Mesh : {Body.Get(),Head.Get(),Staff.Get()})
        if(UMaterialInstanceDynamic* Mat=Mesh->CreateDynamicMaterialInstance(0)) Mat->SetVectorParameterValue(TEXT("Color"),FLinearColor(.12f,.2f,.65f));
}
void AArcaneCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    UEnhancedInputComponent* EIC=Cast<UEnhancedInputComponent>(PlayerInputComponent); if(!EIC) return;
    if(APlayerController* PC=Cast<APlayerController>(Controller)) if(ULocalPlayer* LP=PC->GetLocalPlayer())
        if(UEnhancedInputLocalPlayerSubsystem* Sub=LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()) if(InputContext) Sub->RemoveMappingContext(InputContext);
    InputContext=NewObject<UInputMappingContext>(this);
    auto Make=[&](FKey Key,EInputActionValueType Type=EInputActionValueType::Boolean) { UInputAction* A=NewObject<UInputAction>(InputContext); A->ValueType=Type; InputContext->MapKey(A,Key); return A; };
#define PRESS(Key,Fn) EIC->BindAction(Make(EKeys::Key),ETriggerEvent::Started,this,&AArcaneCharacter::Fn)
#define HELD(Key,Fn) EIC->BindAction(Make(EKeys::Key),ETriggerEvent::Triggered,this,&AArcaneCharacter::Fn)
    HELD(W,Forward); HELD(S,Back); HELD(A,Left); HELD(D,Right);
    EIC->BindAction(Make(EKeys::MouseX,EInputActionValueType::Axis1D),ETriggerEvent::Triggered,this,&AArcaneCharacter::Turn);
    EIC->BindAction(Make(EKeys::MouseY,EInputActionValueType::Axis1D),ETriggerEvent::Triggered,this,&AArcaneCharacter::Look);
    EIC->BindAction(Make(EKeys::MouseWheelAxis,EInputActionValueType::Axis1D),ETriggerEvent::Triggered,this,&AArcaneCharacter::Zoom);
    UInputAction* JumpAction=Make(EKeys::SpaceBar); EIC->BindAction(JumpAction,ETriggerEvent::Started,this,&AArcaneCharacter::StartJump); EIC->BindAction(JumpAction,ETriggerEvent::Completed,this,&AArcaneCharacter::EndJump);
    UInputAction* SprintAction=Make(EKeys::LeftShift); EIC->BindAction(SprintAction,ETriggerEvent::Started,this,&AArcaneCharacter::StartSprint); EIC->BindAction(SprintAction,ETriggerEvent::Completed,this,&AArcaneCharacter::StopSprint); EIC->BindAction(SprintAction,ETriggerEvent::Canceled,this,&AArcaneCharacter::StopSprint);
    UInputAction* WalkAction=Make(EKeys::LeftControl); EIC->BindAction(WalkAction,ETriggerEvent::Started,this,&AArcaneCharacter::StartWalk); EIC->BindAction(WalkAction,ETriggerEvent::Completed,this,&AArcaneCharacter::StopWalk); EIC->BindAction(WalkAction,ETriggerEvent::Canceled,this,&AArcaneCharacter::StopWalk);
    PRESS(LeftAlt,Dodge); PRESS(C,ToggleView); PRESS(Tab,ToggleLock); HELD(LeftMouseButton,Basic);
    PRESS(Q,SkillQ); PRESS(E,SkillE); PRESS(R,SkillR); PRESS(F,SkillF);
    PRESS(One,Element1); PRESS(Two,Element2); PRESS(Three,Element3); PRESS(Four,Element4); PRESS(Five,Element5); PRESS(Six,Element6); PRESS(Seven,Element7); PRESS(Eight,Element8); PRESS(Nine,Element9);
    PRESS(U,Upgrade); PRESS(J,AllocateINT); PRESS(K,AllocateVIT); PRESS(L,AllocateWIS); PRESS(F5,SaveProgress); PRESS(F9,LoadProgress);
#undef PRESS
#undef HELD
}
void AArcaneCharacter::PawnClientRestart()
{
    Super::PawnClientRestart();
    if(APlayerController* PC=Cast<APlayerController>(Controller)) if(ULocalPlayer* LP=PC->GetLocalPlayer())
        if(UEnhancedInputLocalPlayerSubsystem* Sub=LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()) if(InputContext) Sub->AddMappingContext(InputContext,0);
}
void AArcaneCharacter::Move(float F,float R)
{
    if(!Stats->IsAlive()||Stats->IsStaggered()||!Controller) return;
    const FRotator Yaw(0,Controller->GetControlRotation().Yaw,0);
    AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X),F); AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y),R);
}
void AArcaneCharacter::Turn(const FInputActionValue& V) { if(!Combat->LockedTarget) AddControllerYawInput(V.Get<float>()); }
void AArcaneCharacter::Look(const FInputActionValue& V) { if(!Combat->LockedTarget) AddControllerPitchInput(-V.Get<float>()); }
void AArcaneCharacter::Zoom(const FInputActionValue& V) { CameraDistance=FMath::Clamp(CameraDistance-60*V.Get<float>(),200.f,750.f); }
void AArcaneCharacter::StartJump() { if(Stats->IsAlive()&&!Stats->IsStaggered()) Jump(); }
void AArcaneCharacter::Dodge()
{
    const float T=GetWorld()->GetTimeSeconds(); const bool Air=GetCharacterMovement()->IsFalling();
    if(T<DodgeReadyAt||Stats->IsStaggered()||(Air&&bAirDashUsed)||!Stats->TrySpend(0,0,25)) return;
    FVector D=GetLastMovementInputVector().GetSafeNormal2D(); if(D.IsNearlyZero()) D=GetActorForwardVector();
    if(Air) bAirDashUsed=true;
    LaunchCharacter(D*1000+FVector(0,0,Air?20:110),true,true); DodgeReadyAt=T+.8f; Stats->SetInvulnerable(.32f);
}
void AArcaneCharacter::ToggleView()
{
    bFirstPerson=!bFirstPerson; Arm->bEnableCameraLag=!bFirstPerson;
    GetMesh()->SetOwnerNoSee(bFirstPerson);
    for(UStaticMeshComponent* Mesh : {Body.Get(),Head.Get(),Staff.Get()}) Mesh->SetOwnerNoSee(bFirstPerson);
}
void AArcaneCharacter::ToggleLock() { if(Stats->IsAlive()) Combat->ToggleLock(); }
void AArcaneCharacter::Basic(){Combat->Cast(-1);} void AArcaneCharacter::SkillQ(){Combat->Cast(0);} void AArcaneCharacter::SkillE(){Combat->Cast(1);} void AArcaneCharacter::SkillR(){Combat->Cast(2);} void AArcaneCharacter::SkillF(){Combat->Cast(3);}
#define ELEMENT(N,Name) void AArcaneCharacter::Element##N(){Combat->SelectElement(EArcaneElement::Name);}
ELEMENT(1,Fire) ELEMENT(2,Ice) ELEMENT(3,Wooden) ELEMENT(4,Water) ELEMENT(5,Lightning) ELEMENT(6,Wind) ELEMENT(7,Earth) ELEMENT(8,Light) ELEMENT(9,Darkness)
#undef ELEMENT
void AArcaneCharacter::Upgrade(){Stats->EnhanceWeapon();} void AArcaneCharacter::AllocateINT(){Stats->AllocatePoint(EArcaneAttribute::INT);} void AArcaneCharacter::AllocateVIT(){Stats->AllocatePoint(EArcaneAttribute::VIT);} void AArcaneCharacter::AllocateWIS(){Stats->AllocatePoint(EArcaneAttribute::WIS);}
void AArcaneCharacter::Tick(float DT)
{
    Super::Tick(DT);
    const float T=GetWorld()->GetTimeSeconds();
    if(!Stats->IsAlive()&&!bDead) { bDead=true; RespawnAt=T+2.5f; Combat->ClearLock(); GetCharacterMovement()->StopMovementImmediately(); GetCharacterMovement()->DisableMovement(); Stats->Message(TEXT("Defeated - returning to checkpoint")); }
    if(bDead)
    {
        if(T>=RespawnAt) { SetActorLocation(Checkpoint,false,nullptr,ETeleportType::TeleportPhysics); GetCharacterMovement()->SetMovementMode(MOVE_Walking); Stats->ResetVitals(); Stats->SetInvulnerable(2); Combat->ResetCooldowns(); bDead=false; bSprint=false; bAirDashUsed=false; }
        return;
    }
    if(!GetCharacterMovement()->IsFalling()) bAirDashUsed=false;
    const bool bRunning=!bWalk&&bSprint&&Stats->Stamina>1&&GetVelocity().SizeSquared2D()>100;
    if(bRunning) Stats->Stamina=FMath::Max(0.f,Stats->Stamina-38*DT);
    GetCharacterMovement()->MaxWalkSpeed=Stats->Combat.MS*Stats->MoveMultiplier()*(bRunning?1.55f:bWalk?.48f:1.f);
    Combat->UpdateLock(DT);
    const AArcaneEnemy* Enemy=Cast<AArcaneEnemy>(Combat->LockedTarget.Get());
    const float DesiredDistance=Enemy&&Enemy->IsBoss()?FMath::Max(560.f,CameraDistance):CameraDistance;
    Arm->TargetArmLength=FMath::FInterpTo(Arm->TargetArmLength,bFirstPerson?0.f:DesiredDistance,DT,12);
}
void AArcaneCharacter::SaveProgress()
{
    if(!Stats->IsAlive()) return;
    UArcaneSaveGame* Save=Cast<UArcaneSaveGame>(UGameplayStatics::CreateSaveGameObject(UArcaneSaveGame::StaticClass())); if(!Save) return;
    Save->Level=Stats->Level; Save->XP=Stats->XP; Save->Gold=Stats->Gold; Save->Cores=Stats->MonsterCores; Save->Points=Stats->AttributePoints; Save->TECH=Stats->TECH;
    Save->Attributes=Stats->Attributes; Save->Weapon=Stats->Weapon; Save->MasteryXP=Stats->MasteryXP; Save->Element=Combat->Element;
    Stats->Message(UGameplayStatics::SaveGameToSlot(Save,TEXT("ArcaneProfile"),0)?TEXT("Progress saved"):TEXT("Save failed"));
}
void AArcaneCharacter::LoadProgress()
{
    if(!Stats->IsAlive()) return;
    UArcaneSaveGame* Save=Cast<UArcaneSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("ArcaneProfile"),0));
    if(!Save||Save->Schema!=1){Stats->Message(TEXT("No compatible save"));return;}
    Stats->Level=FMath::Clamp(Save->Level,1,100); Stats->XP=FMath::Max(0,Save->XP); Stats->Gold=FMath::Max(0,Save->Gold); Stats->MonsterCores=FMath::Max(0,Save->Cores); Stats->AttributePoints=FMath::Max(0,Save->Points); Stats->TECH=FMath::Max(5,Save->TECH);
    Stats->Attributes=Save->Attributes; Stats->Weapon=Save->Weapon; Stats->MasteryXP=Save->MasteryXP; Combat->SelectElement(Save->Element); Combat->ClearLock(); Combat->ResetCooldowns();
    Stats->Recalculate(true); Stats->ResetVitals(); Stats->SetInvulnerable(2); SetActorLocation(Checkpoint,false,nullptr,ETeleportType::TeleportPhysics); GetCharacterMovement()->StopMovementImmediately(); Stats->Message(TEXT("Progress loaded"));
}
