#include "AegisShieldComponent.h"
#include "AegisRules.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

UAegisShieldComponent::UAegisShieldComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
    Shield = Aegis::Capacity;
}

void UAegisShieldComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UAegisShieldComponent, Shield);
}

int32 UAegisShieldComponent::AbsorbHit(int32 Damage)
{
    if (!GetOwner() || !GetOwner()->HasAuthority() || !GetWorld() || Damage <= 0)
        return 0;

    const auto Hit = Aegis::Resolve(Shield, Damage);
    // Replace the pending timer even at zero. Sustained fire suppresses recovery.
    GetWorld()->GetTimerManager().SetTimer(Recovery, this, &UAegisShieldComponent::Pulse,
        FMath::Max(PulseInterval, 0.01f), true, FMath::Max(RecoveryDelay, 0.01f));
    SetShield(Hit.Remaining);
    return Hit.Overflow;
}

void UAegisShieldComponent::Pulse()
{
    const int32 Next = Aegis::Recharge(Shield);
    // Clear before broadcasting so a hit triggered by a listener can rearm recovery.
    if (Next == Aegis::Capacity)
        GetWorld()->GetTimerManager().ClearTimer(Recovery);
    SetShield(Next);
}

void UAegisShieldComponent::SetShield(int32 Value)
{
    if (Shield == Value) return;
    GetOwner()->FlushNetDormancy();
    const int32 Previous = Shield;
    Shield = Value;
    OnShieldChanged.Broadcast(Previous, Shield);
}

void UAegisShieldComponent::OnRep_Shield(int32 Previous)
{
    OnShieldChanged.Broadcast(Previous, Shield);
}

void UAegisShieldComponent::EndPlay(const EEndPlayReason::Type Reason)
{
    if (GetWorld()) GetWorld()->GetTimerManager().ClearTimer(Recovery);
    Super::EndPlay(Reason);
}
