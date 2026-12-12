#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ArcaneHUD.generated.h"

UCLASS()
class ARCANECHRONICLES_API AArcaneHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
private:
    void Bar(float X,float Y,float W,float H,float Fraction,FLinearColor Color,const FString& Label);
};
