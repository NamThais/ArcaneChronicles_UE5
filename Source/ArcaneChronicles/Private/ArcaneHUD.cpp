#include "ArcaneHUD.h"
#include "ArcaneCharacter.h"
#include "ArcaneEnemy.h"
#include "ArcaneStatsComponent.h"
#include "ArcaneCombatComponent.h"
#include "ArcaneRules.h"
#include "Engine/Canvas.h"
#include "Engine/World.h"

void AArcaneHUD::Bar(float X,float Y,float W,float H,float Fraction,FLinearColor Color,const FString& Text)
{
    DrawRect(FLinearColor(.62f,.43f,.15f,.95f),X-1,Y-1,W+2,H+2);
    DrawRect(FLinearColor(.025f,.025f,.04f,.95f),X,Y,W,H);
    DrawRect(Color,X+1,Y+1,(W-2)*FMath::Clamp(Fraction,0.f,1.f),H-2);
    DrawText(Text,FLinearColor::White,X+6,Y+1,nullptr,.9f);
}
void AArcaneHUD::DrawHUD()
{
    Super::DrawHUD(); if(!Canvas) return;
    AArcaneCharacter* P=Cast<AArcaneCharacter>(GetOwningPawn()); if(!P||!P->Stats||!P->Combat)return;
    UArcaneStatsComponent* S=P->Stats; UArcaneCombatComponent* C=P->Combat;
    const float W=Canvas->ClipX,H=Canvas->ClipY; const float BW=FMath::Min(340.f,W*.34f);
    const FLinearColor Gold(.95f,.76f,.38f), Muted(.75f,.8f,.85f);
    DrawRect(FLinearColor(.018f,.02f,.035f,.83f),14,12,BW+24,194);
    DrawText(FString::Printf(TEXT("ARCANE CHRONICLES  |  Mage Lv.%d"),S->Level),Gold,22,18,nullptr,1.f);
    Bar(24,45,BW,19,S->HP/FMath::Max(1.f,S->Combat.MaxHP),FLinearColor(.65f,.07f,.13f),FString::Printf(TEXT("HP %.0f / %.0f"),S->HP,S->Combat.MaxHP));
    Bar(24,69,BW,19,S->MP/FMath::Max(1.f,S->Combat.MaxMP),FLinearColor(.055f,.27f,.75f),FString::Printf(TEXT("MP %.0f / %.0f"),S->MP,S->Combat.MaxMP));
    Bar(24,93,BW,19,S->Stamina/FMath::Max(1.f,S->MaxStamina),FLinearColor(.12f,.53f,.24f),FString::Printf(TEXT("Stamina %.0f"),S->Stamina));
    Bar(24,117,BW,19,S->ClassResource/100.f,FLinearColor(.55f,.16f,.8f),FString::Printf(TEXT("%s %.0f / 100"),*UArcaneRules::ResourceName(S->CharacterClass),S->ClassResource));
    Bar(24,141,BW,12,static_cast<float>(S->XP)/S->XPToNext(),FLinearColor(.64f,.48f,.14f),FString::Printf(TEXT("XP %d / %d"),S->XP,S->XPToNext()));
    DrawText(FString::Printf(TEXT("Gold %d   Cores %d   TECH %d   Points %d"),S->Gold,S->MonsterCores,S->TECH,S->AttributePoints),Muted,24,158,nullptr,.9f);
    DrawText(FString::Printf(TEXT("MATK %.0f  |  Staff +%d  |  Mastery XP %d"),S->Combat.MATK,S->Weapon.Enhancement,S->MasteryXP.FindRef(S->Weapon.Type)),Muted,24,178,nullptr,.9f);
    const float CX=W*.5f,CY=H*.5f;
    DrawLine(CX-7,CY,CX-2,CY,Gold,1.5f); DrawLine(CX+2,CY,CX+7,CY,Gold,1.5f); DrawLine(CX,CY-7,CX,CY-2,Gold,1.5f); DrawLine(CX,CY+2,CX,CY+7,Gold,1.5f);
    if(const AArcaneEnemy* Enemy=Cast<AArcaneEnemy>(C->LockedTarget.Get()))
    {
        const float TW=FMath::Min(440.f,W*.36f); const float X=CX-TW*.5f;
        DrawRect(FLinearColor(.02f,.02f,.03f,.85f),X-8,12,TW+16,74);
        DrawText(FString::Printf(TEXT("%s  Lv.%d%s"),*Enemy->DisplayName,Enemy->MonsterLevel,Enemy->IsBoss()?*FString::Printf(TEXT("  Phase %d"),Enemy->GetPhase()):TEXT("")),Gold,X,17,nullptr,1.f);
        Bar(X,38,TW,19,Enemy->Stats->HP/FMath::Max(1.f,Enemy->Stats->Combat.MaxHP),FLinearColor(.65f,.1f,.13f),FString::Printf(TEXT("%.0f / %.0f"),Enemy->Stats->HP,Enemy->Stats->Combat.MaxHP));
        DrawText(FString::Printf(TEXT("Aura: %s"),*Enemy->Stats->ActiveElements()),Muted,X,61,nullptr,.9f);
    }
    const float SlotWidth=FMath::Min(190.f,(W-44.f)/4.f),SX=CX-2*SlotWidth,SY=H-117;
    const FLinearColor Color=UArcaneRules::ElementColor(C->Element);
    DrawText(FString::Printf(TEXT("ELEMENT: %s   [1-9 to change]"),*UArcaneRules::ElementName(C->Element)),Color,SX,SY-22,nullptr,1.1f);
    const TCHAR* Keys[]={TEXT("Q"),TEXT("E"),TEXT("R"),TEXT("F")};
    for(int32 I=0;I<4;++I)
    {
        FArcaneSkill Skill=C->GetSkill(I); const float CD=C->CooldownLeft(I); const bool Ready=CD<=0&&S->MP>=Skill.MPCost&&S->ClassResource>=Skill.ResourceCost;
        const float X=SX+I*SlotWidth;
        DrawRect(Ready?Gold:FLinearColor(.33f,.33f,.4f),X,SY,SlotWidth-5,71); DrawRect(FLinearColor(.025f,.025f,.045f,.96f),X+1,SY+1,SlotWidth-7,69);
        DrawText(FString::Printf(TEXT("[%s] %s"),Keys[I],*Skill.Name.ToString()),Color,X+6,SY+6,nullptr,.85f);
        DrawText(CD>0?FString::Printf(TEXT("CD %.1fs"),CD):Ready?TEXT("READY"):TEXT("NO RESOURCE"),Ready?FLinearColor(.4f,1,.55f):Muted,X+6,SY+29,nullptr,.9f);
        DrawText(FString::Printf(TEXT("MP %.0f | AP %.0f"),Skill.MPCost,Skill.ResourceCost),Muted,X+6,SY+49,nullptr,.85f);
    }
    DrawText(TEXT("WASD Move | LMB Bolt | Alt Dodge | Tab Lock | C Camera | Shift Sprint"),Muted,18,H-37,nullptr,.88f);
    DrawText(TEXT("U Enhance | J/K/L INT/VIT/WIS | F5 Save | F9 Load"),Muted,18,H-19,nullptr,.88f);
    if(GetWorld()->GetTimeSeconds()-S->LastMessageTime<4.f) DrawText(S->LastMessage,Gold,FMath::Max(18.f,CX-200),H*.65f,nullptr,1.2f);
}
