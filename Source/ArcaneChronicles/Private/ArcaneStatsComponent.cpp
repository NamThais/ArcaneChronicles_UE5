#include "ArcaneStatsComponent.h"
#include "ArcaneRules.h"
#include "Engine/World.h"

UArcaneStatsComponent::UArcaneStatsComponent() { PrimaryComponentTick.bCanEverTick=true; }
float UArcaneStatsComponent::Now() const { return GetWorld()?GetWorld()->GetTimeSeconds():0.f; }
void UArcaneStatsComponent::BeginPlay() { Super::BeginPlay(); if(bPlayer) Recalculate(true); }
void UArcaneStatsComponent::Message(const FString& Text) { LastMessage=Text; LastMessageTime=Now(); }
void UArcaneStatsComponent::Recalculate(bool bRefill)
{
    if(!bPlayer) return;
    Combat=UArcaneRules::Calculate(Attributes,Weapon,Level);
    if(bRefill) { HP=Combat.MaxHP; MP=Combat.MaxMP; Stamina=MaxStamina; }
    else { HP=FMath::Clamp(HP,0.f,Combat.MaxHP); MP=FMath::Clamp(MP,0.f,Combat.MaxMP); }
    OnChanged.Broadcast();
}
void UArcaneStatsComponent::ResetVitals()
{
    HP=Combat.MaxHP; MP=Combat.MaxMP; Stamina=MaxStamina; ClassResource=0;
    AuraMask=0; AuraUntil=SlowUntil=StaggerUntil=BurnUntil=NextBurn=BurnDPS=InvulnerableUntil=0;
    BurnSource.Reset(); OnChanged.Broadcast();
}
void UArcaneStatsComponent::ConfigureEnemy(int32 EnemyLevel,float Health,float Attack,float MagicDefense)
{
    Level=FMath::Max(1,EnemyLevel); Combat.MaxHP=Health; Combat.MaxMP=0;
    Combat.ATK=Attack; Combat.MATK=Attack; Combat.DEF=MagicDefense; Combat.MDEF=MagicDefense;
    Combat.CritRate=.03f; Combat.PEN=0; Combat.MS=340; ResetVitals();
}
bool UArcaneStatsComponent::CanEquip(const FArcaneWeapon& Candidate) const
{
    return Level>=Candidate.RequiredLevel && TECH>=Candidate.RequiredTECH && (!Candidate.bRestrictClass || CharacterClass==Candidate.RequiredClass);
}
bool UArcaneStatsComponent::Equip(const FArcaneWeapon& Candidate)
{
    if(!CanEquip(Candidate)) { Message(TEXT("Weapon requirements not met")); return false; }
    Weapon=Candidate; Recalculate(); return true;
}
bool UArcaneStatsComponent::EnhanceWeapon()
{
    if(!IsAlive() || Weapon.Enhancement>=10 || MonsterCores<8 || Gold<20) { Message(TEXT("Enhance: 8 cores + 20 gold, max +10")); return false; }
    MonsterCores-=8; Gold-=20; ++Weapon.Enhancement; Recalculate(); Message(FString::Printf(TEXT("Staff enhanced +%d"),Weapon.Enhancement)); return true;
}
bool UArcaneStatsComponent::AllocatePoint(EArcaneAttribute Attribute)
{
    if(AttributePoints<=0) { Message(TEXT("No attribute points")); return false; }
    switch(Attribute) { case EArcaneAttribute::STR: ++Attributes.STR; break; case EArcaneAttribute::AGI: ++Attributes.AGI; break; case EArcaneAttribute::INT: ++Attributes.INT; break; case EArcaneAttribute::VIT: ++Attributes.VIT; break; case EArcaneAttribute::DEX: ++Attributes.DEX; break; case EArcaneAttribute::WIS: ++Attributes.WIS; break; default:return false; }
    --AttributePoints; Recalculate(); return true;
}
void UArcaneStatsComponent::AddXP(int32 Amount)
{
    if(!bPlayer || Amount<=0 || Level>=100) return;
    XP+=Amount; bool bLevelUp=false;
    while(Level<100 && XP>=XPToNext()) { XP-=XPToNext(); ++Level; ++TECH; AttributePoints+=3; bLevelUp=true; }
    if(Level>=100) XP=0;
    if(bLevelUp) { Recalculate(IsAlive()); Message(FString::Printf(TEXT("Level up! LV %d | +3 attribute points per level"),Level)); }
    else OnChanged.Broadcast();
}
bool UArcaneStatsComponent::TrySpend(float Mana,float Resource,float StaminaCost)
{
    Mana=FMath::Max(0.f,Mana); Resource=FMath::Max(0.f,Resource); StaminaCost=FMath::Max(0.f,StaminaCost);
    if(!IsAlive() || MP<Mana || ClassResource<Resource || Stamina<StaminaCost) return false;
    MP-=Mana; ClassResource-=Resource; Stamina-=StaminaCost; OnChanged.Broadcast(); return true;
}
void UArcaneStatsComponent::SetInvulnerable(float Seconds) { InvulnerableUntil=FMath::Max(InvulnerableUntil,Now()+Seconds); }
bool UArcaneStatsComponent::IsStaggered() const { return Now()<StaggerUntil; }
float UArcaneStatsComponent::MoveMultiplier() const { return IsStaggered()?0.f:Now()<SlowUntil?.55f:1.f; }
FString UArcaneStatsComponent::ActiveElements() const
{
    FString Out; if(Now()>=AuraUntil) return Out;
    for(int32 I=0;I<9;++I) if(AuraMask&(1u<<I)) { if(!Out.IsEmpty()) Out+=TEXT(" + "); Out+=UArcaneRules::ElementName(static_cast<EArcaneElement>(I)); }
    return Out;
}
bool UArcaneStatsComponent::ApplyDamage(float Damage,UArcaneStatsComponent* Source)
{
    if(!IsAlive() || Damage<=0 || Now()<InvulnerableUntil) return false;
    HP=FMath::Max(0.f,HP-Damage);
    const bool bDead=HP<=0;
    if(bDead && !bPlayer && IsValid(Source) && Source->bPlayer)
    {
        Source->Gold+=GoldReward; Source->MonsterCores+=CoreReward;
        Source->Message(FString::Printf(TEXT("Defeated: +%d XP, +%d gold, +%d cores"),XPReward,GoldReward,CoreReward));
        Source->AddXP(XPReward); Source->OnChanged.Broadcast();
    }
    OnChanged.Broadcast(); return bDead;
}
FArcaneHit UArcaneStatsComponent::ReceiveHit(UArcaneStatsComponent* Source,const FArcaneSkill& Skill)
{
    FArcaneHit Hit;
    if(!IsAlive() || !IsValid(Source) || Source==this || Source->bPlayer==bPlayer || Now()<InvulnerableUntil) return Hit;
    if(Now()>=AuraUntil) AuraMask=0;
    const uint16 Bit=UArcaneRules::ElementBit(Skill.Element);
    const bool bNew=Bit!=0 && (AuraMask&Bit)==0;
    uint16 ReactionMask=0;
    if(bNew)
    {
        AuraMask|=Bit; AuraUntil=Now()+7.f;
        const int32 Tier=UArcaneRules::CountBits(AuraMask);
        if(Tier>=2) { ReactionMask=AuraMask; Hit.ReactionTier=Tier; Hit.Reaction=UArcaneRules::ReactionName(AuraMask); }
        if(Tier==3) { AuraMask=0; AuraUntil=0; }
    }
    Hit.bCritical=FMath::FRand()<Source->Combat.CritRate;
    const float Power=Skill.bMagical?Source->Combat.MATK:Source->Combat.ATK;
    const float Defense=Skill.bMagical?Combat.MDEF:Combat.DEF;
    const float Damage=UArcaneRules::CalculateDamage(Power,Skill.BaseDamage,Skill.Scaling,Defense,Source->Combat.PEN,ElementalResistance.FindRef(Skill.Element),Source->ElementalBonus.FindRef(Skill.Element),Hit.bCritical,Source->Combat.CritDMG)*(Hit.ReactionTier==3?1.7f:Hit.ReactionTier==2?1.25f:1.f);
    Hit.Damage=FMath::Min(HP,Damage);
    if(Hit.Damage<=0) return Hit;
    if(ReactionMask)
    {
        if(ReactionMask&UArcaneRules::ElementBit(EArcaneElement::Ice)) SlowUntil=FMath::Max(SlowUntil,Now()+2.5f);
        if(ReactionMask&UArcaneRules::ElementBit(EArcaneElement::Lightning)) StaggerUntil=FMath::Max(StaggerUntil,Now()+.65f);
        if(ReactionMask&UArcaneRules::ElementBit(EArcaneElement::Fire)) { BurnUntil=Now()+3; NextBurn=Now()+1; BurnDPS=Damage*.12f; BurnSource=Source; }
    }
    if(Source->bPlayer && Source->CharacterClass==EArcaneClass::Mage && Source->IsAlive())
    {
        Source->ClassResource=FMath::Min(100.f,Source->ClassResource+5.f+Hit.ReactionTier*4.f);
        Source->MasteryXP.FindOrAdd(Source->Weapon.Type)++;
        Source->Message(Hit.Reaction.IsEmpty()?FString::Printf(TEXT("%s %.0f damage"),Hit.bCritical?TEXT("CRIT"):TEXT("Hit"),Hit.Damage):FString::Printf(TEXT("%s | %.0f damage"),*Hit.Reaction,Hit.Damage));
        Source->OnChanged.Broadcast();
    }
    Hit.bKilled=ApplyDamage(Damage,Source);
    return Hit;
}
void UArcaneStatsComponent::TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime,TickType,ThisTickFunction);
    if(!IsAlive()) return;
    if(bPlayer) { MP=FMath::Min(Combat.MaxMP,MP+Combat.MPRegen*DeltaTime); Stamina=FMath::Min(MaxStamina,Stamina+22.f*DeltaTime); }
    const float T=Now();
    if(BurnDPS>0 && NextBurn<=T && NextBurn<=BurnUntil)
    {
        ApplyDamage(BurnDPS,BurnSource.Get()); NextBurn+=1.f;
        if(NextBurn>BurnUntil) BurnDPS=0;
    }
}
