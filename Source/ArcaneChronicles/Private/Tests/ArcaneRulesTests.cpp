#include "ArcaneRules.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArcaneReactionCoverage, "ArcaneChronicles.Rules.ReactionCoverage", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FArcaneReactionCoverage::RunTest(const FString& Parameters)
{
    int32 Pairs=0,Triples=0;
    for(uint16 Mask=1;Mask<512;++Mask)
    {
        const int32 N=UArcaneRules::CountBits(Mask);
        const FString Name=UArcaneRules::ReactionName(Mask);
        if(N==2){++Pairs; TestFalse(TEXT("Pair is named"),Name.IsEmpty());}
        else if(N==3){++Triples; TestFalse(TEXT("Triple is named"),Name.IsEmpty());}
        else TestTrue(TEXT("Only pairs/triples have reactions"),Name.IsEmpty());
    }
    TestEqual(TEXT("Pair count"),Pairs,36); TestEqual(TEXT("Triple count"),Triples,84);
    const TArray<EArcaneElement> A={EArcaneElement::Fire,EArcaneElement::Ice};
    const TArray<EArcaneElement> B={EArcaneElement::Ice,EArcaneElement::Fire};
    TestEqual(TEXT("Thermal shock"),UArcaneRules::FindReaction(A),FString(TEXT("Thermal Shock")));
    TestEqual(TEXT("Order independent"),UArcaneRules::FindReaction(A),UArcaneRules::FindReaction(B));
    const TArray<EArcaneElement> C={EArcaneElement::Lightning,EArcaneElement::Fire,EArcaneElement::Ice};
    TestEqual(TEXT("Elemental Cataclysm"),UArcaneRules::FindReaction(C),FString(TEXT("Elemental Cataclysm")));
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArcaneDamageRules, "ArcaneChronicles.Rules.DamageAndSkills", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FArcaneDamageRules::RunTest(const FString& Parameters)
{
    const float Damage=UArcaneRules::CalculateDamage(100,10,1,0,0,0,0,false,1.5f);
    TestTrue(TEXT("Unmitigated"),FMath::IsNearlyEqual(Damage,110.f));
    TestTrue(TEXT("Defense mitigates"),UArcaneRules::CalculateDamage(100,10,1,100,0,0,0,false,1.5f)<Damage);
    TestTrue(TEXT("Crit increases"),UArcaneRules::CalculateDamage(100,10,1,0,0,0,0,true,1.5f)>Damage);
    TestTrue(TEXT("Resistance mitigates"),UArcaneRules::CalculateDamage(100,10,1,0,0,.3f,0,false,1.5f)<Damage);
    FArcaneAttributes A; FArcaneWeapon W;
    const float Before=UArcaneRules::Calculate(A,W,1).MATK;
    W.Enhancement=5; TestTrue(TEXT("Enhancement increases MATK"),UArcaneRules::Calculate(A,W,1).MATK>Before);
    const float After=UArcaneRules::Calculate(A,W,1).MATK; ++A.INT;
    TestTrue(TEXT("INT increases MATK"),UArcaneRules::Calculate(A,W,1).MATK>After);
    for(int32 E=0;E<9;++E) for(int32 Slot=0;Slot<4;++Slot)
    {
        const FArcaneSkill S=UArcaneRules::Skill(static_cast<EArcaneElement>(E),Slot);
        TestFalse(TEXT("Skill name"),S.Name.IsNone()); TestTrue(TEXT("Skill cooldown/range"),S.Cooldown>0&&S.Range>0&&S.Radius>0);
        TestEqual(TEXT("Skill element"),static_cast<int32>(S.Element),E);
        if(Slot==3) TestTrue(TEXT("Ultimate resource gate"),S.ResourceCost>0);
    }
    return true;
}
#endif
