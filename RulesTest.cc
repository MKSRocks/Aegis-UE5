#include "AegisRules.h"

constexpr bool CheckShield(int Points)
{
    for (int Damage = -1; Damage <= 250; ++Damage)
    {
        const auto Hit = Aegis::Resolve(Points, Damage);
        if (Hit.Remaining < 0 || Hit.Remaining > Points || Hit.Overflow < 0) return false;
        if (Hit.Overflow && Hit.Remaining) return false;
        if (Points - Hit.Remaining + Hit.Overflow != (Damage > 0 ? Damage : 0)) return false;
    }
    const int Next = Aegis::Recharge(Points);
    return Next == (Points > 90 ? 100 : Points + 10);
}

int main()
{
    for (int Points = 0; Points <= 100; ++Points)
        if (!CheckShield(Points)) return 1;
    return 0;
}
