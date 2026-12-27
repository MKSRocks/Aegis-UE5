# Aegis | Unreal Engine 5
A replicated shield component for a multiplayer action RPG. A player with 35 shield takes a 50-point hit. The server consumes 35 and passes 15 to health. Another hit two seconds later restarts the recovery delay, even though the shield is empty.

## Add to a C++ character
1. Copy AegisRules.h, AegisShieldComponent.h and AegisShieldComponent.cpp into the same game module as your character. Keep RulesTest.cc outside Source. The sample module uses Core, CoreUObject, Engine and NetCore.
2. Build the editor target. In a replicated Character Blueprint, add Aegis Shield as a default component.
3. On the server, route positive integer damage through Absorb Hit once. Subtract only the return value from health. Replace any existing full-damage subtraction to avoid double hits. Keep the health write on the authority branch.
4. Initialize the HUD from Shield on possession. Bind On Shield Changed to update the bar using Current / 100.0. A transition from positive to zero can trigger a local shield-break effect.

## Networking choices
The server owns damage validation and recovery. BlueprintAuthorityOnly is a Blueprint execution restriction. The C++ guard independently checks authority. AbsorbHit is not an RPC. Never let a client choose the amount of damage.

Replicate the resulting shield value. The server broadcasts changes directly and clients receive OnRep_Shield. Replication can coalesce intermediate values, so the delegate is suitable for a HUD but cannot guarantee every hit effect. A single looping timer replaces per-frame tick and stops at full charge.

## Two-player Play In Editor check
Run as listen server with two players. On the server, deal 65 and then 50 damage to the same character. Expect shield 35 then 0 and health loss 15. Hit again for 5 after two seconds. Expect 5 more health lost. From that last hit expect 10 shield at 3 seconds, then 10 every 0.25 seconds until full at 5.25 seconds. Check both views after replication and repeat with a late joiner.

## Standalone test
In a Visual Studio developer shell run `cl /std:c++17 /W4 /WX /TP RulesTest.cc` then `RulesTest.exe`. Exit code zero indicates success. Tests cover all 101 shield values against damage from -1 to 250, plus recharge saturation. The standalone test does not exercise Unreal networking or timers.

## Build verification
AegisDemoEditor compiled and linked on UE 5.9, Win64 Development. The standalone test passed 25,452 damage cases and 101 recharge checks. Multiplayer playtesting remains pending.

Extract AegisDemo.zip to build the minimal source project. Generate Visual Studio project files from AegisDemo.uproject and build Development Editor. The archive contains the module and target files, with no binaries or playable level.
