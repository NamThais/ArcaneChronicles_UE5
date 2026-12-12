#include "ArcaneRules.h"

namespace
{
    struct FReactionEntry { uint16 Mask; const TCHAR* Name; };
    constexpr FReactionEntry Reactions[] = {
#include "ArcaneReactionTable.inl"
    };
    const TCHAR* SkillNames[9][4] = {
        {TEXT("Fireball"),TEXT("Flame Wave"),TEXT("Meteor Fall"),TEXT("Infernal Dragon")},
        {TEXT("Frost Lance"),TEXT("Ice Storm"),TEXT("Crystal Prison"),TEXT("Absolute Zero")},
        {TEXT("Thorn Orb"),TEXT("Briar Wave"),TEXT("Verdant Domain"),TEXT("Worldroot Awakening")},
        {TEXT("Aqua Orb"),TEXT("Tidal Wave"),TEXT("Ocean Domain"),TEXT("Abyssal Deluge")},
        {TEXT("Thunder Bolt"),TEXT("Chain Lightning"),TEXT("Thunder Cage"),TEXT("Divine Judgment")},
        {TEXT("Gale Orb"),TEXT("Wind Cutter"),TEXT("Cyclone Domain"),TEXT("Tempest Ascension")},
        {TEXT("Stone Orb"),TEXT("Seismic Wave"),TEXT("Earth Domain"),TEXT("Titan's Wrath")},
        {TEXT("Radiant Orb"),TEXT("Holy Wave"),TEXT("Sacred Domain"),TEXT("Celestial Dawn")},
        {TEXT("Void Orb"),TEXT("Shadow Wave"),TEXT("Abyssal Domain"),TEXT("Nightfall Cataclysm")}
    };
}
uint16 UArcaneRules::ElementBit(EArcaneElement E)
{
    const uint8 I = static_cast<uint8>(E);
    return I < 9 ? static_cast<uint16>(1u << I) : 0;
}
int32 UArcaneRules::CountBits(uint16 Mask)
{
    int32 N=0; while(Mask) { N += Mask & 1u; Mask >>= 1; } return N;
}
FString UArcaneRules::ReactionName(uint16 Mask)
{
    for (const auto& Row : Reactions) if (Row.Mask == Mask) return Row.Name;
    return FString();
}
FString UArcaneRules::FindReaction(const TArray<EArcaneElement>& Elements)
{
    uint16 Mask=0; for (auto E : Elements) Mask |= ElementBit(E);
    return ReactionName(Mask);
}
FString UArcaneRules::ElementName(EArcaneElement E)
{
    static const TCHAR* Names[] = {TEXT("Fire"),TEXT("Ice"),TEXT("Wooden"),TEXT("Water"),TEXT("Lightning"),TEXT("Wind"),TEXT("Earth"),TEXT("Light"),TEXT("Darkness"),TEXT("Arcane")};
    return Names[FMath::Clamp(static_cast<int32>(E),0,9)];
}
FLinearColor UArcaneRules::ElementColor(EArcaneElement E)
{
    static const FLinearColor Colors[] = {{1,.12f,.015f},{.16f,.78f,1},{.2f,1,.12f},{.04f,.35f,1},{.65f,.24f,1},{.15f,1,.65f},{.65f,.35f,.08f},{1,.8f,.25f},{.55f,.03f,.7f},{.38f,.65f,1}};
    return Colors[FMath::Clamp(static_cast<int32>(E),0,9)];
}
FString UArcaneRules::ResourceName(EArcaneClass C)
{
    switch(C) {case EArcaneClass::Fighter:return TEXT("Battle Spirit");case EArcaneClass::Assassin:return TEXT("Shadow Energy");case EArcaneClass::Swordsman:return TEXT("Sword Intent");case EArcaneClass::Archer:return TEXT("Focus");default:return TEXT("Arcane Power");}
}
FArcaneSkill UArcaneRules::Skill(EArcaneElement E, int32 Slot)
{
    FArcaneSkill S; S.Element=E;
    if (Slot<0) { S.Name=TEXT("Arcane Bolt"); return S; }
    Slot=FMath::Clamp(Slot,0,3);
    S.Name=FName(SkillNames[FMath::Clamp(static_cast<int32>(E),0,8)][Slot]);
    S.Kind=static_cast<EArcaneSpellKind>(Slot);
    switch(Slot) {
    case 0: S.BaseDamage=22; S.Scaling=1.3f; S.MPCost=12; S.Cooldown=2; S.Radius=95; S.Speed=2100; break;
    case 1: S.BaseDamage=28; S.Scaling=1.45f; S.MPCost=20; S.Cooldown=4; S.Radius=150; S.Speed=1800; break;
    case 2: S.BaseDamage=7; S.Scaling=.48f; S.MPCost=28; S.Cooldown=8; S.Radius=420; S.Duration=4; S.TickInterval=.8f; break;
    default: S.BaseDamage=70; S.Scaling=2.6f; S.MPCost=20; S.ResourceCost=60; S.Cooldown=14; S.Radius=580; S.Duration=.55f; break;
    }
    return S;
}
FArcaneCombatStats UArcaneRules::Calculate(const FArcaneAttributes& A,const FArcaneWeapon& W,int32 Level)
{
    FArcaneCombatStats S;
    const float Upgrade=1.f+.1f*FMath::Clamp(W.Enhancement,0,10);
    const float L=FMath::Max(1,Level)-1;
    S.MaxHP=100+12*A.VIT+10*L; S.MaxMP=40+8*A.WIS+5*L;
    S.ATK=5+3*A.STR+W.ATK*Upgrade; S.MATK=5+3*A.INT+W.MATK*Upgrade;
    S.DEF=5+2*A.VIT; S.MDEF=5+1.5f*A.WIS; S.CritRate=FMath::Clamp(.03f+.004f*A.DEX,0.f,.65f);
    S.CritDMG=1.5f; S.PEN=.5f*A.DEX; S.CDR=FMath::Clamp(.003f*A.WIS,0.f,.4f);
    S.MPRegen=2+.35f*A.WIS; S.MS=FMath::Clamp(450+5.f*A.AGI,450.f,800.f);
    return S;
}
float UArcaneRules::CalculateDamage(float Power,float Base,float Scaling,float Defense,float Pen,float Resist,float Bonus,bool bCrit,float CritMult)
{
    return FMath::Max(0.f,(Base+Power*Scaling))*100.f/(100.f+FMath::Max(0.f,Defense-Pen))*(1.f-FMath::Clamp(Resist,-.5f,.9f))*(1.f+FMath::Clamp(Bonus,-.9f,3.f))*(bCrit?FMath::Max(1.f,CritMult):1.f);
}
