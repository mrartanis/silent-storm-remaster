#include "TestSupport.h"
#include "NativeCoverSnapshot.h"
#include "../../Main/aiMap.h"
#include "../../Main/aiPath.h"
#include "../../Main/RPGAttackMech.h"
#include "../../Main/RPGGame.h"
#include "../../Main/RPGItem.h"
#include "../../Main/RPGItemSet.h"
#include "../../Main/RPGUnit.h"
#include "../../Main/RPGUnitMission.h"
#include "../../Main/RPGToHit.h"
#include "../../Main/wMain.h"
#include "../../Main/wUnitServer.h"
#include "../../DBFormat/DataRPG.h"
#include "../../DBFormat/DataMap.h"
#include "../../Main/wUnitAttack.h"
#include "../../Main/wUnitAttackExec.h"
#include "../../Main/aiInventory.h"
#include "../../Main/aiActions.h"
#include "../../Main/aiCombatLog.h"
#include "../../Main/aiMisc.h"
#include "../../Main/aiUnit.h"
#include "../../Main/aiUnitState.h"
#include "../../Main/aiWeapon.h"
#include "../../Main/aistate.h"
#include "../../DBFormat/DataAnimation.h"
#include <cstring>

namespace NWorld
{
EUnitCommandResult CanUnitLaunchRocket(CUnitServer*, const NAI::SUnitPosition&, const CVec3&, int, NRPG::IWeaponItem*);
EUnitCommandResult CanUnitThrowKnife(CUnitServer*, const NAI::SUnitPosition&, const CVec3&, NRPG::IMeleeWeaponItem*);
}

namespace UpstreamTests
{
namespace
{
void DistantMeleeApproach(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    auto* network = world->GetPathNetwork();
    const auto origin = actor->GetPosition().GetCP();
    vector<NAI::SPathPlace> nearby;
    network->GetNearPlaces(SSphere(origin, 15.f), &nearby);
    const auto farPlace = std::find_if(nearby.begin(), nearby.end(), [&](auto& place) {
        place.SetPose(NAI::CM_STAND);
        const auto offset = NAI::SPosition(place, network).GetCP() - origin;
        return fabs(offset.z) < 0.1f && fabs(offset) > 8.f && network->IsPassable(place);
    });
    Require(farPlace != nearby.end(), "distant melee fixture needs free ground beyond the attacker search radius");
    const auto destination = NAI::SPosition(*farPlace, network).GetCP();
    vector<NAI::SPathPlace> approaches;
    NWorld::GetMeleeAttackPlaces(actor, origin, &approaches);
    Require(!approaches.empty(), "nearby melee target has no approaches in the native control");
    approaches.clear();
    NWorld::GetMeleeAttackPlaces(actor, destination, &approaches);
    Require(!approaches.empty(), "distant melee target has no approaches because search is centered on the attacker");
    Require(std::all_of(approaches.begin(), approaches.end(), [&](const auto& place) {
        return NWorld::IsWithinHumanReach(NAI::SPosition(place, network).GetCP(), destination, F_MELEE_DISTANCE);
    }), "melee approach search returned a point outside the attacker's reach from the target");
}
NWorld::CUnitServer* EquipAccuracyActor(NWorld::CWorld* world, NDb::CRPGWeapon* weaponRecord = nullptr)
{
    auto* actor = MovementPolicyActor(world);
    auto* mission = actor->GetUnitRPG();
    auto* inventory = mission->GetInventory();
    if (inventory->Get(NDb::SLOT_1))
        inventory->TakeOff(NDb::SLOT_1);
    auto* record = weaponRecord ? weaponRecord : NDatabase::GetTable<NDb::CRPGWeapon>()->GetRecord(26);
    Require(IsValid(record) && IsValid(record->pInnerClip), "cover precision fixture lacks a loaded native weapon");
    CObj<NRPG::CWeaponItem> weapon = new NRPG::CWeaponItem(record);
    Require(inventory->Equip(NDb::SLOT_1, weapon) && inventory->Activate(NDb::SLOT_1) &&
        weapon->SetShootMode(NDb::SM_Snap), "cover precision fixture could not activate the native weapon");
    actor->SetUndrawItem(false);
    actor->animator.SetActiveItem(true);
    actor->animator.SetWeaponAnimation(mission->GetWeaponType());
    actor->animator.SetWeaponName(record->szAnimName.c_str());
    return actor;
}

void FractionalUnitCover(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = EquipAccuracyActor(world);
    auto* mission = actor->GetUnitRPG();
    vector<NRPG::CAttackPortion> attacks;
    Require(mission->CreateAttack(&attacks, false) && !attacks.empty() && attacks.front().nK > 0,
        "cover precision fixture has no native piercing attack");
    const auto position = actor->GetPosition();
    const auto origin = actor->GetAttackOrigin(position);
    const int piercing = attacks.front().nK;
    const bool first = mission->IsFirstTurn();
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    for (const auto& target : units) {
        if (!IsValid(target) || target.GetPtr() == actor || !target->CanFight())
            continue;
        CObj<NRPG::CCoverInfo> cover = world->GetGame()->CalcCovers(origin, attacks.front(), actor, target,
            NAI::HL_ANY, actor->GetMinClearDistance());
        const auto snapshot = CoverSnapshot(cover);
        const auto penetrating = std::count_if(snapshot.hits.begin(), snapshot.hits.end(),
            [](const auto& ray) { return ray.penetrate; });
        if (penetrating == 0)
            continue;
        const float average = (snapshot.piercing / float(penetrating)) / piercing;
        const float precise = (100.f * penetrating / snapshot.hits.size()) * average;
        const float legacy = int(float((100 * penetrating) / snapshot.hits.size()) * average);
        if (precise == legacy)
            continue;
        const auto targetPosition = target->GetPosition();
        const int distance = int(fabs(origin - targetPosition.GetCP()) * FP_INV_GRID_STEP);
        const bool backstab = !target->IsUnitVisible(actor);
        const bool night = world->GetGame()->IsNight();
        auto calculate = [&](float coverage) {
            CObj<NRPG::CUnitToHitCalcer> calcer = new NRPG::CUnitToHitCalcer(actor, position.GetPose(), distance, origin, targetPosition.pos,
                0, 0, coverage, first, night, CVec3(1, 1, 1), NAI::HL_ANY, target, 0, backstab);
            return calcer->GetToHit();
        };
        for (int skill = 10; skill <= 130; ++skill) {
            mission->GetRPGUnit()->Skills(NDb::ST_SHOOTING).SetConst(skill);
            const int expected = calculate(precise);
            const int truncatedCoverResult = calculate(legacy);
            if (expected == truncatedCoverResult)
                continue;
            int actual = 0;
            NRPG::CheckToHit(actor, target, 0, NAI::HL_ANY, {}, cover, first, &actual);
            Require(actual == expected, "native unit shot discarded fractional cover before calculating its hit chance");
            return;
        }
    }
    Require(false, "native map cover fixture has no hit chance sensitive to fractional piercing");
}

void NativeHitArithmetic(const char* databasePath, const char* resourcePath, int test)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    if (test == 2) {
        auto rain = NWorld::IWorld::WEATHER_RAIN;
        CMemoryStream fields;
        { CStructureSaver writer(fields, CStructureSaver::WRITE); writer.Add(2, &rain); }
        fields.Seek(0);
        CStructureSaver reader(fields, CStructureSaver::READ);
        static_cast<NWorld::CWeatherTracker&>(*world).operator&(reader);
    }
    auto* actor = EquipAccuracyActor(world);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    const auto target = std::find_if(units.begin(), units.end(), [&](const auto& unit) {
        return IsValid(unit) && unit.GetPtr() != actor && unit->CanFight();
    });
    Require(target != units.end(), "accuracy fixture has no living target");
    const auto position = actor->GetPosition();
    const auto origin = actor->GetAttackOrigin(position);
    const auto destination = (*target)->GetPosition();
    const int distance = test == 2 ? 6 : 21;
    CObj<NRPG::CTileToHitCalcer> tile = new NRPG::CTileToHitCalcer(actor, position.GetPose(), distance,
        origin, 0, 67.29f, true, true, VNULL3, destination.GetCenter(), 0);
    CObj<NRPG::CUnitToHitCalcer> unit = new NRPG::CUnitToHitCalcer(actor, position.GetPose(), distance,
        origin, destination.pos, 0, 0, 67.29f, true, true, VNULL3, NAI::HL_ANY, *target, 0, false);
    auto* mission = actor->GetUnitRPG();
    auto* calcer = test == 0 ? static_cast<NRPG::CToHitCalcer*>(tile.GetPtr()) : unit.GetPtr();
    if (test == 2)
        mission->GetToHitConstants()->fICModifier = 3.17f;
    bool observed = false;
    bool observedCover = false;
    bool observedUnit = false;
    const int maxSkill = test == 2 ? 160 : 100;
    for (int skill = 25; skill <= maxSkill; skill += 3) {
        mission->GetRPGUnit()->Skills(NDb::ST_SHOOTING).SetConst(skill);
        if (test == 2)
            (*target)->GetUnitRPG()->GetRPGUnit()->Skills(NDb::ST_IC).SetConst(skill / 2);
        for (int step = 1; step < 30; ++step) {
            const float light = step / 30.f;
            calcer->ptIllumination = CVec3(light, light, light);
            const int hit = calcer->GetToHit();
            if (test < 2) {
                const float raw = calcer->fToHit;
                if (raw > 2.f && raw < 99.f && raw - int(raw) >= 0.5f) {
                    Require(hit == int(raw), "native firearm chance rounded up instead of truncating");
                    return;
                }
                continue;
            }
            const float add = unit->GetAllAdd();
            const float firstRound = unit->GetFRMult();
            const float illumination = unit->GetLight();
            const float attackMultiplier = (std::max)(0.f, (add * firstRound) * illumination);
            if (attackMultiplier != (std::max)(0.f, (add * illumination) * firstRound)) {
                observed = true;
                Require(unit->GetAllMult() == attackMultiplier, "native shot applied light before first-round penalty");
            }
            float coverPerk = 1.f;
            mission->HasPerk(0x48, &coverPerk);
            const float scope = unit->sWeaponInfo.fScopeFactor;
            const float range = (scope + 1.f) * 100.f / (distance + scope);
            const float area = unit->GetTArea();
            unit->fHitCover = (3700.f + step * 29.f) / 47.f;
            const float coverage = ((100.f - range) * ((unit->fHitCover * 0.01f * coverPerk) * area) + range) * 0.01f;
            const float byDivision = ((100.f - range) * ((unit->fHitCover / 100.f * coverPerk) * area) + range) / 100.f;
            if (coverage != byDivision) {
                observedCover = true;
                Require(unit->CToHitCalcer::GetCA() == coverage, "native cover conversion lost original float operation order");
            }
            const float defense = unit->GetTAuraEvasionAdd() +
                (*target)->GetUnitRPG()->GetIC() / mission->GetToHitConstants()->fICModifier;
            const float combined = unit->GetCA() * unit->GetAllMult() + unit->GetCarefulShootPerk();
            const float aura = unit->GetAuraToHitAdd();
            const float weather = unit->GetWeatherPenalty();
            const float expected = std::clamp(float(double(combined) + aura - weather - defense), 2.f, 100.f);
            const float previous = std::clamp(combined + aura - defense - weather, 2.f, 100.f);
            if (expected != previous) {
                observedUnit = true;
                unit->GetToHit();
                Require(unit->fToHit == expected, "native unit shot applied defense before weather");
            }
        }
    }
    Require(test == 2 && observed, "native accuracy fixture did not distinguish truncation or first-round order");
    Require(observedCover, "native accuracy fixture did not distinguish original cover multiplication");
    Require(observedUnit, "native accuracy fixture did not distinguish original unit defense and weather order");
}

void NativeAIShotInput(const char* databasePath, const char* resourcePath, bool launcher)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    NDb::CRPGWeapon* record = nullptr;
    if (launcher) {
        CDBIterator<NDb::CRPGWeapon> rows(*NDatabase::GetTable<NDb::CRPGWeapon>());
        while (!record && rows.MoveNext()) {
            auto* candidate = rows.Get();
            if (candidate->bBazookaLogic && !candidate->nPanzerkleinType && IsValid(candidate->pItem) &&
                IsValid(candidate->pInnerClip) && candidate->shootModes[NDb::SM_Snap])
                record = candidate;
        }
        Require(IsValid(record), "AI shot fixture needs a loaded handheld launcher");
    }
    auto* actor = EquipAccuracyActor(world, record);
    auto* shooter = NAI::GetAIUnit(actor);
    Require(IsValid(shooter), "AI shot fixture lacks the native shooter wrapper");
    shooter->Synchronize(false);
    auto* item = dynamic_cast<NRPG::CWeaponItem*>(actor->GetUnitRPG()->GetInventory()->GetActive());
    auto* current = shooter->GetAIInventory()->GetCurrentItem();
    Require(IsValid(item) && IsValid(current) && current->GetInventoryItem() == item &&
        (dynamic_cast<NAI::CAIRocketLauncherWeapon*>(current) != nullptr) == launcher,
        "AI shot fixture did not recognize its selected native weapon type");
    const auto position = shooter->GetUnitPosition();
    const auto muzzle = actor->GetAttackOrigin(position, false);
    Require(fabs(muzzle - position.GetEyePosition()) > 0.01f, "AI shot fixture needs distinct eye and muzzle positions");
    actor->GetUnitRPG()->GetRPGUnit()->Skills(NDb::ST_SHOOTING).SetConst(100);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    for (const auto& unit : units) {
        if (!IsValid(unit) || unit.GetPtr() == actor || !unit->CanFight())
            continue;
        auto* target = NAI::GetAIUnit(unit);
        if (!IsValid(target))
            continue;
        target->Synchronize(false);
        const float cover = shooter->GetCoverForFixedUnit(position, unit, item, NAI::HL_ANY);
        if (!(cover > 0))
            continue;
        CObj<NRPG::CAIUnitToHitCalcer> expected = new NRPG::CAIUnitToHitCalcer(shooter, position,
            target, cover, NAI::HL_ANY, 0, item, 0);
        if (launcher) {
            const int chance = shooter->GetToHitWithWeapon(target, position, NAI::HL_ANY,
                dynamic_cast<NAI::CAIRocketLauncherWeapon*>(current));
            if (chance <= 0)
                continue;
            Require(shooter->GetToHit(target, position, NAI::HL_ANY) == chance,
                "AI hit prediction discarded the current rocket-launcher weapon");
        } else {
            Require(fabs(expected->ptAttacker - muzzle) < 0.0001f,
                "AI shot accuracy used the unit's eyes rather than its weapon muzzle");
        }
        return;
    }
    Require(false, "AI shot fixture found no native target with usable cover");
}

void AIFirearmBudget(const char* databasePath, const char* resourcePath, bool partialBurst)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = EquipAccuracyActor(world);
    auto* shooter = NAI::GetAIUnit(actor);
    auto* mission = actor->GetUnitRPG();
    auto* inventory = mission->GetInventory();
    auto* held = dynamic_cast<NRPG::CWeaponItem*>(inventory->GetActive());
    Require(IsValid(held) && IsValid(shooter), "AI budget fixture needs a real active firearm and owner");
    NDb::CRPGWeapon* candidate = nullptr;
    CDBIterator<NDb::CRPGWeapon> weapons(*NDatabase::GetTable<NDb::CRPGWeapon>());
    while (!candidate && weapons.MoveNext()) {
        auto* weapon = weapons.Get();
        if (weapon != held->GetDBWeapon() && !weapon->bBazookaLogic && !weapon->nPanzerkleinType &&
            IsValid(weapon->pItem) && IsValid(weapon->pInnerClip) && IsValid(weapon->pWeaponType) &&
            weapon->pWeaponType != held->GetDBWeapon()->pWeaponType && weapon->shootModes[NDb::SM_Snap] &&
            (!partialBurst || (weapon->nRoF >= 18 && weapon->shootModes[NDb::SM_ShortBurst])))
            candidate = weapon;
    }
    Require(IsValid(candidate), "AI budget fixture needs a loaded candidate with a distinct preparation record");
    candidate->pWeaponType->nPrepareCost = 7;
    held->GetDBWeapon()->pWeaponType->nPrepareCost = 2;
    CObj<NRPG::CWeaponItem> item = new NRPG::CWeaponItem(candidate);
    Require(item->SetShootMode(partialBurst ? NDb::SM_ShortBurst : NDb::SM_Snap) && item->GetAmmoQuantity() >= 3,
        "AI budget fixture did not load the required fire mode and rounds");
    CObj<NAI::CAIFireArmsWeapon> weapon = new NAI::CAIFireArmsWeapon(shooter, item);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    const auto target = std::find_if(units.begin(), units.end(), [&](const auto& unit) {
        return IsValid(unit) && unit != actor && unit->CanFight() && IsValid(NAI::GetAIUnit(unit));
    });
    Require(target != units.end(), "AI budget fixture has no native target wrapper");
    auto* targetAI = NAI::GetAIUnit(*target);
    const auto position = actor->GetPosition();
    const int heldPrep = mission->GetActionAP(position.GetPose(), NRPG::AC_PREPARE);
    CObj<NRPG::IInventoryItem> saved = inventory->TakeOff(NDb::SLOT_1);
    Require(inventory->Equip(NDb::SLOT_1, item), "AI budget fixture could not equip its reference candidate");
    const int candidatePrep = mission->GetActionAP(position.GetPose(), NRPG::AC_PREPARE);
    Require(IsValid(inventory->TakeOff(NDb::SLOT_1)) && inventory->Equip(NDb::SLOT_1, saved),
        "AI budget fixture could not restore the original active item");
    const int first = weapon->GetShotAP() + candidatePrep;
    const int additional = weapon->GetBurstAP();
    Require(candidatePrep > heldPrep && first > 0 && additional > 0,
        "AI budget fixture does not distinguish held and candidate preparation costs");
    if (!partialBurst) {
        int ap, rounds, damage;
        bool reload;
        weapon->GetShotParameters(position, targetAI, 90.f, first - 1, &ap, &rounds, &damage, &reload);
        Require(ap == 0 && rounds == 0 && !reload, "AI accepted a candidate shot below its actual preparation budget");
        weapon->GetShotParameters(position, targetAI, 90.f, first, &ap, &rounds, &damage, &reload);
        Require(ap == first && rounds == 1 && !reload, "AI priced a candidate shot from the weapon currently held");
    } else {
        int ap, rounds, damage;
        bool reload;
        weapon->GetShotParameters(position, targetAI, 90.f, first + additional, &ap, &rounds, &damage, &reload);
        Require(ap == first + additional && rounds == 2 && !reload,
            "AI short burst exceeded its budget instead of firing the two affordable rounds");
    }
    Require(inventory->GetActive() == held, "AI budget evaluation equipped the candidate prematurely");
}

void AIExposedHeadAccuracy(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = EquipAccuracyActor(world);
    auto* shooter = NAI::GetAIUnit(actor);
    auto* mission = actor->GetUnitRPG();
    auto* held = dynamic_cast<NRPG::CWeaponItem*>(mission->GetInventory()->GetActive());
    Require(IsValid(shooter) && shooter->GetAIUnitState() && IsValid(held), "AI head-shot fixture needs a real firearm and threat state");
    mission->GetRPGUnit()->Skills(NDb::ST_SHOOTING).SetConst(150);
    shooter->Synchronize(false);
    CObj<NAI::CAIShootAction> action = new NAI::CAIShootAction(shooter);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    const NAI::SPlaceWithAP place(actor->GetPosition(), 80);
    for (const auto& target : units) {
        auto* enemy = NAI::GetAIUnit(target);
        if (!IsValid(target) || target == actor || !target->CanFight() || !IsValid(enemy))
            continue;
        shooter->GetAIUnitState()->pEnemy = enemy;
        NAI::CAIShootAction::SInfo shot;
        action->GetInfoInner(place, &shot);
        if (!shot.bCanDo || shot.nToHit <= 50)
            continue;
        vector<NRPG::CAttackPortion> portions;
        shot.pWeapon->GetItem()->CreateNewAttackPortion(&portions, false);
        Require(!portions.empty(), "AI head-shot fixture needs an actual candidate attack portion");
        const auto origin = actor->GetAttackOrigin(place.place, false);
        const auto* type = shot.pWeapon->GetItem()->GetDBWeapon()->pAnimWeaponType.GetPtr();
        const float clearance = type ? type->fMinDistance : 0.f;
        const float head = world->GetGame()->GetCoverForAIUnitPrecise(origin, actor, target, portions.front(), NAI::HL_HEAD, clearance);
        if (head <= 5.f)
            continue;
        const float body = world->GetGame()->GetCoverForAIUnitPrecise(origin, actor, target, portions.front(), NAI::HL_ANY, clearance);
        Require(shot.fCover == body && shot.hitLocation == NAI::HL_HEAD,
            "AI discarded native coverage precision or failed to aim at an exposed head");
        return;
    }
    Require(false, "AI head-shot fixture found no affordable shot above the head exposure and accuracy thresholds");
}

void AINearbyEnemyThreat(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    auto* observer = NAI::GetAIUnit(actor);
    Require(IsValid(observer) && observer->GetAIUnitState(), "threat ranking fixture needs a native observer state");
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    vector<NWorld::CUnitServer*> enemies;
    for (const auto& unit : units) {
        if (IsValid(unit) && unit->CanFight() && actor->GetDiplomacyState(unit) == NDb::DS_ENEMY && IsValid(NAI::GetAIUnit(unit)))
            enemies.push_back(unit.GetPtr());
    }
    Require(enemies.size() >= 2, "threat ranking fixture needs at least two hostile native units");
    auto clear = [](NWorld::CUnitServer* unit) {
        auto* inventory = unit->GetUnitRPG()->GetInventory();
        for (auto slot : {NDb::SLOT_1, NDb::SLOT_2})
            if (inventory->Get(slot))
                inventory->TakeOff(slot);
        while (!inventory->GetItems().empty())
            inventory->Take(inventory->GetItems().front().pItem);
    };
    clear(actor);
    clear(enemies[0]);
    clear(enemies[1]);
    CObj<NRPG::CWeaponItem> rifle = new NRPG::CWeaponItem(NDb::GetWeapon(26));
    auto* strongInventory = enemies[1]->GetUnitRPG()->GetInventory();
    Require(strongInventory->Equip(NDb::SLOT_1, rifle) && strongInventory->Activate(NDb::SLOT_1) && rifle->GetAmmoQuantity() > 0,
        "threat ranking fixture could not equip the second hostile with a loaded firearm");
    auto* network = world->GetPathNetwork();
    const auto origin = actor->GetPosition().GetCP();
    vector<NAI::SPathPlace> nearby;
    network->GetNearPlaces(SSphere(origin, 6.f), &nearby);
    for (auto* enemy : {enemies[0], enemies[1]}) {
        const auto found = std::find_if(nearby.begin(), nearby.end(), [&](auto& point) {
            point.SetPose(NAI::CM_STAND);
            const auto delta = NAI::SPosition(point, network).GetCP() - origin;
            return fabs(delta.z) < 0.1f && fabs(delta) >= 4.f && fabs(delta) < 5.f && network->IsPassable(point) && !network->IsLocked(point);
        });
        Require(found != nearby.end(), "threat ranking fixture needs living hostiles inside the same nearest cluster");
        auto pose = enemy->GetPosition();
        pose.pos.p = *found;
        pose.pos.p.SetDirection(NRPG::GetShootDirection(network, pose.pos.p, origin));
        network->Unlock(enemy);
        enemy->SetPosition(pose);
        enemy->animator.PlaceUnit(pose);
        network->Lock(enemy, pose.pos.p);
    }
    MarkNewDGFrame();
    world->GetAIMap()->Sync();
    auto* weak = NAI::GetAIUnit(enemies[0]);
    auto* strong = NAI::GetAIUnit(enemies[1]);
    enemies[1]->GetRPG()->GetRPGUnit()->Skills(NDb::ST_SHOOTING).SetConst(150);
    enemies[1]->GetUnitRPG()->SpendAP(enemies[1]->GetAP());
    for (auto* unit : {observer, weak, strong})
        unit->Synchronize(false);
    Require(strong->GetAP() == 0 && strong->GetMaxAP() > 20 &&
        IsValid(strong->GetAIInventory()->GetCurrentFireArms()),
        "threat ranking fixture lost the candidate firearm or its maximum-versus-live AP distinction");
    auto* state = observer->GetAIUnitState();
    state->enemies.data.units = {weak, strong};
    state->enemies.bModified = true;
    state->Update();
    Require(state->pEnemy == strong, "AI ranked enemies from the observer weapon rather than the hostile candidate's firearm and maximum AP");
}

void AICandidateClearance(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = EquipAccuracyActor(world);
    auto* ai = NAI::GetAIUnit(actor);
    auto* active = dynamic_cast<NRPG::CWeaponItem*>(actor->GetUnitRPG()->GetInventory()->GetActive());
    Require(IsValid(ai) && IsValid(active), "candidate-clearance fixture needs a native shooter and carried weapon");
    NDb::CRPGWeapon* record = nullptr;
    CDBIterator<NDb::CRPGWeapon> weapons(*NDatabase::GetTable<NDb::CRPGWeapon>());
    while (!record && weapons.MoveNext()) {
        auto* candidate = weapons.Get();
        if (!candidate->bBazookaLogic && !candidate->nPanzerkleinType && IsValid(candidate->pInnerClip) &&
            IsValid(candidate->pAnimWeaponType) && candidate->pAnimWeaponType != active->GetDBWeapon()->pAnimWeaponType &&
            candidate->shootModes[NDb::SM_Snap])
            record = candidate;
    }
    Require(IsValid(record), "candidate-clearance fixture needs another authored weapon clearance record");
    CObj<NRPG::CWeaponItem> weapon = new NRPG::CWeaponItem(record);
    const auto position = actor->GetPosition();
    const auto origin = actor->GetAttackOrigin(position, false);
    vector<NRPG::CAttackPortion> attack;
    weapon->CreateNewAttackPortion(&attack, false);
    Require(!attack.empty(), "candidate-clearance fixture needs an actual loaded attack");
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    for (const auto& target : units) {
        if (!IsValid(target) || target == actor || !target->CanFight())
            continue;
        auto* type = record->pAnimWeaponType.GetPtr();
        type->fMinDistance = 1.f;
        const float clear = ai->GetCoverForFixedUnitPrecise(position, target, weapon, NAI::HL_ANY);
        if (clear <= 0.f)
            continue;
        type->fMinDistance = fabs(target->GetPosition().GetCP() - origin) + 3.f;
        CObj<NRPG::CCoverInfo> cover = world->GetGame()->CalcCovers(origin, attack.front(), actor, target,
            NAI::HL_ANY, type->fMinDistance, true);
        const auto source = CoverSnapshot(cover);
        if (std::any_of(source.hits.begin(), source.hits.end(), [](const auto& ray) { return ray.penetrate; }))
            continue;
        Require(ai->GetCoverForFixedUnitPrecise(position, target, weapon, NAI::HL_ANY) <= 0.f &&
            actor->GetUnitRPG()->GetInventory()->GetActive() == active,
            "AI accepted a shot blocked by the candidate weapon's clearance while another weapon was active");
        return;
    }
    Require(false, "candidate-clearance fixture found no distinguishing native blocked target");
}

void AIRocketCandidateSafety(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = EquipAccuracyActor(world);
    auto* ai = NAI::GetAIUnit(actor);
    auto* inventory = actor->GetUnitRPG()->GetInventory();
    auto* active = dynamic_cast<NRPG::CWeaponItem*>(inventory->GetActive());
    NDb::CRPGWeapon* rocket = nullptr;
    CDBIterator<NDb::CRPGWeapon> weapons(*NDatabase::GetTable<NDb::CRPGWeapon>());
    while (!rocket && weapons.MoveNext()) {
        auto* candidate = weapons.Get();
        if (candidate->bBazookaLogic && !candidate->nPanzerkleinType && IsValid(candidate->pInnerClip) &&
            IsValid(candidate->pAnimWeaponType) && candidate->shootModes[NDb::SM_Snap] && candidate->nMaxRange > 12)
            rocket = candidate;
    }
    Require(IsValid(rocket) && IsValid(active) && IsValid(ai), "rocket planning fixture lacks a loaded launcher and ordinary short-range weapon");
    if (inventory->Get(NDb::SLOT_2))
        inventory->TakeOff(NDb::SLOT_2);
    CObj<NRPG::CWeaponItem> candidate = new NRPG::CWeaponItem(rocket);
    Require(inventory->Equip(NDb::SLOT_2, candidate) && candidate->SetShootMode(NDb::SM_Snap) && candidate->GetAmmoQuantity() > 0,
        "rocket planning fixture could not install the inactive native launcher");
    ai->Synchronize(false);
    Require(ai->GetAIInventory()->GetBestRocketLaunchers() && ai->GetAIInventory()->GetBestRocketLaunchers()->GetItem() == candidate,
        "native AI inventory did not choose the loaded candidate launcher");
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    const auto hostile = std::find_if(units.begin(), units.end(), [&](const auto& unit) {
        return IsValid(unit) && unit->CanFight() && actor->GetDiplomacyState(unit) == NDb::DS_ENEMY && IsValid(NAI::GetAIUnit(unit));
    });
    Require(hostile != units.end(), "rocket planning fixture needs a native hostile group representative");
    NAI::SAIState state;
    state.pWorld = world.GetPtr();
    state.pPlayer = actor->GetPlayer();
    ai->SetAIState(&state);
    struct RestoreAIState { NAI::IAIUnit* ai; ~RestoreAIState() { ai->SetAIState(nullptr); } } restore{ai};
    NAI::SAIUnitGroup group;
    group.AddUnit(NAI::GetAIUnit(*hostile));
    group.fNearestAlly = 8.f;
    state.enemyGroups = {group};
    const auto position = actor->GetPosition();
    const NAI::SPlaceWithAP place(position, 100);
    CObj<NAI::CAILaunchRocketAction> aim = new NAI::CAILaunchRocketAction(ai);
    auto* rifle = active->GetDBWeapon();
    const int rifleRange = rifle->nMaxRange;
    bool verified = false;
    actor->SetScriptToHit(100);
    for (const auto& direction : {CVec3(1,0,0),CVec3(-1,0,0),CVec3(0,1,0),CVec3(0,-1,0)}) {
        if (mode == 1) {
            rocket->nMaxRange = 5;
            const CVec3 primary = position.GetCP() + direction * 3.6f - CVec3(0, 0, 0.6f);
            const CVec3 fallback = position.GetCP() + direction * 1.9f;
            const auto* ally = state.GetNearestUnit(fallback, true, true, nullptr);
            Require(ally == ai, "rocket fallback fixture needs a live friendly unit inside the fallback radius");
            if (!NRPG::CanShootRocketSafely(actor, position, fallback, candidate))
                continue;
            Require(!NRPG::CanShootRocketSafely(actor, position, primary, candidate), "primary rocket point should be beyond the authored range");
            state.enemyGroups.front().ptCenter = primary;
            NAI::CAILaunchRocketAction::SInfo info;
            aim->GetInfoInner(place, &info);
            Require(!info.bCanDo && inventory->GetActive() == active, "AI accepted an otherwise clear rocket fallback beside a friendly unit");
            verified = true;
            break;
        }
        const CVec3 point = position.GetCenter() + direction * 6.f;
        inventory->Activate(NDb::SLOT_2);
        if (NWorld::CanUnitLaunchRocket(actor, position, point, 0, candidate) != NWorld::UCR_OK) {
            inventory->Activate(NDb::SLOT_1);
            continue;
        }
        inventory->Activate(NDb::SLOT_1);
        state.enemyGroups.front().ptCenter = point;
        rifle->nMaxRange = 2;
        NAI::CAILaunchRocketAction::SInfo info;
        aim->GetInfoInner(place, &info);
        rifle->nMaxRange = rifleRange;
        Require(info.bCanDo && info.pWeapon->GetItem() == candidate && info.ptTarget == point && inventory->GetActive() == active,
            "AI rejected an open candidate rocket shot using the range of the weapon in its hand");
        if (mode == 2) {
            ai->SetAP(100, 100);
            Require(aim->CanDo(place), "cache fixture could not score its actual rocket shot");
            CObj<NAI::CAILog> log = NAI::CreateAILog();
            state.enemyGroups.clear();
            aim->Do(log);
            list<CPtr<NWorld::CCommand>> commands;
            log->GetWorldCommands(&commands);
            Require(!commands.empty(), "issuing the scored rocket command recomputed the group search");
            aim->ResetInfoHash();
            Require(!aim->CanDo(place), "reset did not invalidate the previously scored rocket action");
        }
        verified = true;
        break;
    }
    Require(verified, "rocket planning fixture could not find an open native launch ray");
}

void AIThrowKnifeCandidateAP(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = EquipAccuracyActor(world);
    auto* ai = NAI::GetAIUnit(actor);
    auto* mission = actor->GetUnitRPG();
    mission->GetRPGUnit()->Skills(NDb::ST_THROWING).SetConst(100);
    auto* inventory = mission->GetInventory();
    auto* firearm = inventory->GetActive();
    NDb::CRPGMeleeWeapon* blade = nullptr;
    CDBIterator<NDb::CRPGMeleeWeapon> weapons(*NDatabase::GetTable<NDb::CRPGMeleeWeapon>());
    while (!blade && weapons.MoveNext()) {
        auto* weapon = weapons.Get();
        if (weapon->bThrowing && !weapon->nPanzerkleinType && IsValid(weapon->pItem) && IsValid(weapon->pItem->pModel))
            blade = weapon;
    }
    Require(IsValid(ai) && ai->GetAIUnitState() && IsValid(blade), "knife AP fixture needs a native throwing blade and AI state");
    blade->nMinAP = blade->nMaxAP = 22;
    CObj<NRPG::CMeleeWeaponItem> knife = new NRPG::CMeleeWeaponItem(blade);
    if (inventory->Get(NDb::SLOT_2))
        inventory->TakeOff(NDb::SLOT_2);
    Require(inventory->Equip(NDb::SLOT_2, knife), "knife AP fixture could not place the inactive authored knife in inventory");
    ai->Synchronize(false);
    auto* selected = ai->GetAIInventory()->GetBestThrowingWeapon();
    Require(IsValid(selected) && selected->GetItem() == knife, "knife AP fixture did not choose the inactive native blade");
    const auto position = actor->GetPosition();
    const int cost = mission->GetActionAP(position.GetPose(), NRPG::AC_THROW_KNIFE, knife);
    Require(cost > mission->GetActionAP(position.GetPose(), NRPG::AC_THROW_KNIFE), "knife AP control did not distinguish the actual selected blade and active weapon");
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    auto* map = world->GetAIMap();
    CObj<NAI::CAIThrowKnifeAction> action = new NAI::CAIThrowKnifeAction(ai);
    for (const auto& target : units) {
        if (!IsValid(target) || target == actor || !target->CanFight() || !IsValid(NAI::GetAIUnit(target)))
            continue;
        CVec3 head;
        if (!map->GetUnitHLPos(&head, map->GetHull(target), NAI::HL_HEAD) ||
            NWorld::CanUnitThrowKnife(actor, position, head, knife) != NWorld::UCR_OK ||
            NWorld::CanUnitThrowKnife(actor, position, target->GetPosition().GetCP(), knife) != NWorld::UCR_OK)
            continue;
        ai->GetAIUnitState()->pEnemy = NAI::GetAIUnit(target);
        NAI::CAIThrowKnifeAction::SInfo affordable, unaffordable;
        action->GetInfoInner(NAI::SPlaceWithAP(position, cost), &affordable);
        action->GetInfoInner(NAI::SPlaceWithAP(position, cost - 1), &unaffordable);
        Require(affordable.bCanDo && !unaffordable.bCanDo && inventory->GetActive() == firearm,
            "AI throwing action offered the selected knife below its actual AP cost");
        return;
    }
    Require(false, "knife AP fixture did not find a native throwable target");
}
}

S2_TEST(UpstreamAIThrowKnifeCandidateAP, Game()) { AIThrowKnifeCandidateAP(t.Database(), t.Resources()); }
S2_TEST(UpstreamAICandidateClearance, Game()) { AICandidateClearance(t.Database(), t.Resources()); }
S2_TEST(UpstreamAIReuseScoredRocket, Game()) { AIRocketCandidateSafety(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIRocketCandidateSafety, Game()) { AIRocketCandidateSafety(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAIRocketFallbackAlly, Game()) { AIRocketCandidateSafety(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIExposedHeadAccuracy, Game()) { AIExposedHeadAccuracy(t.Database(), t.Resources()); }
S2_TEST(UpstreamAINearbyEnemyThreat, Game()) { AINearbyEnemyThreat(t.Database(), t.Resources()); }
S2_TEST(UpstreamAICandidateFirearmAP, Game()) { AIFirearmBudget(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamAIPartialBurstAP, Game()) { AIFirearmBudget(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamDistantMeleeApproach, Game()) { DistantMeleeApproach(t.Database(), t.Resources()); }
S2_TEST(UpstreamFractionalUnitCover, Game()) { FractionalUnitCover(t.Database(), t.Resources()); }
S2_TEST(UpstreamAccuracyFloatOrder, Game()) { NativeHitArithmetic(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamTileAccuracyTruncation, Game()) { NativeHitArithmetic(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamUnitAccuracyTruncation, Game()) { NativeHitArithmetic(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIAccuracyLauncherFallback, Game()) { NativeAIShotInput(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamAIAccuracyMuzzle, Game()) { NativeAIShotInput(t.Database(), t.Resources(), false); }
}
