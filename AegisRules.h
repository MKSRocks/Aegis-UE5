#pragma once

namespace Aegis
{
    constexpr int Capacity = 100;
    constexpr int RechargeStep = 10;

    struct HitResult
    {
        int Remaining;
        int Overflow;
    };

    constexpr HitResult Resolve(int Shield, int Damage)
    {
        if (Damage <= 0) return {Shield, 0};
        if (Damage >= Shield) return {0, Damage - Shield};
        return {Shield - Damage, 0};
    }

    constexpr int Recharge(int Shield)
    {
        return Shield >= Capacity - RechargeStep ? Capacity : Shield + RechargeStep;
    }
}
