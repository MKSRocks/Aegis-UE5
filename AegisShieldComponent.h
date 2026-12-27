#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimerManager.h"
#include "AegisShieldComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAegisChanged, int32, Previous, int32, Current);

UCLASS(ClassGroup=(Combat), meta=(BlueprintSpawnableComponent))
class UAegisShieldComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UAegisShieldComponent();
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    // Returns the damage that the caller should apply to health on the server.
    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="Aegis")
    int32 AbsorbHit(int32 Damage);

    UPROPERTY(BlueprintAssignable, Category="Aegis")
    FAegisChanged OnShieldChanged;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Shield, Category="Aegis")
    int32 Shield;

protected:
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

    UPROPERTY(EditDefaultsOnly, Category="Aegis", meta=(ClampMin="0.01"))
    float RecoveryDelay = 3.f;

    UPROPERTY(EditDefaultsOnly, Category="Aegis", meta=(ClampMin="0.01"))
    float PulseInterval = 0.25f;

private:
    UFUNCTION()
    void OnRep_Shield(int32 Previous);
    void Pulse();
    void SetShield(int32 Value);
    FTimerHandle Recovery;
};
