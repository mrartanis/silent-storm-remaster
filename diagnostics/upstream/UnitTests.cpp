#include "TestSupport.h"
#include "NativeCannonFixture.h"
#include "../../Main/wMain.h"
#include "../../Main/wUICommands.h"
#include "../../Main/wMainPath.h"
#include "../../Main/wUnitServer.h"
#include "../../Main/wUnitCommands.h"
#include "../../Main/wUnitExec.h"
#include "../../Main/wUnitStates.h"
#include "../../Main/RPGUnit.h"
#include "../../Main/RPGUnitMission.h"
#include "../../Main/RPGGame.h"
#include "../../Main/RPGCritical.h"
#include "../../Main/RPGAttackMech.h"
#include "../../Main/RPGAttackSession.h"
#include "../../Main/RPGItem.h"
#include "../../Main/RPGItemMap.h"
#include "../../Main/RPGItemSet.h"
#include "../../Main/wUnitAttackExec.h"
#include "../../Main/aiGrid.h"
#include "../../Main/aiMoves.h"
#include "../../Main/aiNearestPosition.h"
#include "../../Main/aiPath.h"
#include "../../Main/A5Time.h"
#include "../../Main/GAnimation.h"
#include "../../Main/rpgPerk.h"
#include "../../Main/rpgPerkConstants.h"
#include "../../Main/rpgGlobal.h"
#include "../../Main/A5Script.h"
#include "../../Main/scriptPtr.h"
#include "../../Main/wAckBase.h"
#include "../../Main/eventPlayer.h"
#include "../../DBFormat/DataRPG.h"
#include "../../DBFormat/DataPerk.h"
#include "../../DBFormat/DataMap.h"
#include "../../MiscDll/LogStream.h"
#include "../../MiscDll/Commands.h"
#include "../../Misc/RandomGen.h"
#include <cstring>

namespace UpstreamTests
{
namespace
{
void DamageConsequences(const char* databasePath, const char* resourcePath, int mode)
{
    NativeCannonFixture cannonFixture;
    CObj<NRPG::CGlobalGame> game;
    CObj<NWorld::CWorld> world;
    if (mode == 2) {
        cannonFixture = MakeNativeCannonFixture(databasePath, resourcePath);
        world = cannonFixture.world;
        game = cannonFixture.game;
    } else {
        world = FixtureWorld(databasePath, resourcePath, true, &game);
    }
    Require(IsValid(game->pDifficulty), "world damage fixture needs an authored difficulty record");
    game->pDifficulty->fOurDamageMult = game->pDifficulty->fEnemyDamageMult = 1.f;
    auto* party = MovementPolicyActor(world);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    const auto opponent = std::find_if(units.begin(), units.end(), [&](const auto& unit) {
        return IsValid(unit) && unit->CanFight() && !unit->GetRPG()->IsHero() && !unit->IsEmptyPK() &&
            !unit->IsWearingPK() && party->GetDiplomacyState(unit) == NDb::DS_ENEMY;
    });
    Require(opponent != units.end(), "world damage fixture needs a healthy enemy outside a Panzerklein");
    auto* target = mode == 0 ? party : mode == 2 ? cannonFixture.actor.GetPtr() : opponent->GetPtr();
    auto* attacker = target == party ? opponent->GetPtr() : party;
    auto* targetRPG = target->GetUnitRPG();
    auto* gun = cannonFixture.cannon.GetPtr();
    if (gun) {
        CObj<NWorld::CCmdCannon> order = new NWorld::CCmdCannon(gun);
        CObj<NWorld::CExecCannon> mount = new NWorld::CExecCannon(target, gun, true, order);
        Require(mount->CanDoIt(target->GetPosition()) == NWorld::UCR_OK, "gunner fixture cannot mount its cannon");
        mount->Run();
        world->GetTime()->Set(target->animator.GetTimeEnd());
        mount->AnimationFinished();
        Require(gun->GetCurrentUnit() == target && targetRPG->GetCannonItem() == gun->GetItem(),
            "gunner fixture did not enter the occupied native cannon state");
    }
    auto* progress = attacker->GetUnitRPG()->GetRPGUnit();
    if (mode == 1) {
        auto* table = NDatabase::GetTable<NDb::CMedal>();
        Require(table && IsValid(progress->CMedalsGainer::pPers) && IsValid(progress->CMedalsGainer::pPers->pSide),
            "medal fixture needs a party side and medals");
        CDBIterator<NDb::CMedal> medals(*table);
        NDb::CMedal* award = nullptr;
        while (!award && medals.MoveNext()) {
            if (!medals.Get()->bIsRussianOnly)
                award = medals.Get();
        }
        Require(award, "medal fixture needs a medal that can collect points in this zone");
        award->nPointsToStart = 1000;
        progress->bDisabled = false;
        progress->medalInfos.assign(1, NRPG::CMedalsGainer::SMedalInfo{});
        progress->medalInfos.front().pMedal = award;
        progress->medalInfos.front().bIsCollectingPoints = true;
    }
    while (CObj<NWorld::CUICmd> command = world->GetUICommand()) {}
    auto* armor = targetRPG->GetRPGArmor();
    Require(IsValid(armor) && IsValid(armor->pMaterial), "world damage fixture needs authored body armor");
    CDBIterator<NDb::CRPGDmgToArmor> types(*NDatabase::GetTable<NDb::CRPGDmgToArmor>());
    int type = -1;
    while (type < 0 && types.MoveNext()) {
        if (types.Get()->armors[armor->pMaterial->nDR] > 0)
            type = types.Get()->GetRecordID();
    }
    Require(type >= 0, "world damage fixture needs native damage against flesh");
    const int initialHP = targetRPG->GetTotalVP();
    if (mode == 2)
        targetRPG->GetRPGUnit()->CalcDeathVP(1.f);
    const int damage = mode == 0 ? 15 : mode == 2 ? initialHP : initialHP + 200;
    const float push = mode == 3 ? 0.4f : 0.f;
    if (mode >= 3)
        NGlobal::SetVar("cheat_football", NGlobal::CValue(1.f));
    NRPG::CAttackPortion portion(100000, type, push, damage, damage, 0, 0, attacker->GetUnitRPG(), targetRPG, 1.f, -1);
    portion.rTtrajectory.ptOrigin = target->GetPosition().GetCP();
    portion.rTtrajectory.ptDir = CVec3(0, -1, 0);
    Require(portion.CalcStructDmg(world, armor, 0) == damage, "world damage fixture does not apply its requested damage");
    const int actual = target->ProcessAttack(world, NAI::HL_BODY, &portion, CVec3(1, 0, 0), armor);
    Require(actual == damage && targetRPG->GetTotalVP() == initialHP - damage &&
        target->IsDead() == (mode == 1 || mode >= 3) && target->IsUnconscious() == (mode == 2),
        "native world attack did not apply the fixture's damage and life-state transition");

    if (mode == 1) {
        const auto points = [&] { return progress->medalInfos.front().fPoints; };
        Require(points() == NRPG::GetMedalPoints(NRPG::MPC_KILLED_ENEMY, 0),
            "the native kill did not update the attacker's medal progress exactly once");
        target->ProcessAttack(world, NAI::HL_BODY, &portion, CVec3(1, 0, 0), armor);
        Require(points() == NRPG::GetMedalPoints(NRPG::MPC_KILLED_ENEMY, 0), "a later corpse hit awarded another kill medal");
        return;
    }
    if (mode == 2) {
        Require(!gun->GetCurrentUnit() && !targetRPG->GetCannonItem(), "an incapacitated gunner kept the cannon occupied");
        return;
    }
    int matching = 0;
    while (CObj<NWorld::CUICmd> command = world->GetUICommand()) {
        auto* camera = dynamic_cast<NWorld::CUICmdUnitCamera*>(command.GetPtr());
        if (!camera)
            continue;
        if (mode == 0 && camera->nPriority == NWorld::PR_OUR_UNIT_IS_HIT) {
            const float importance = target->GetRPG()->IsHero() ? 1000.f : float(actual / 10 + 1);
            Require(camera->pUnit == attacker && camera->pUnitTarget == target && !camera->bUseSloMo &&
                camera->fSloMoIncrProbability == importance, "native damage camera used the wrong subjects or priority weight");
            ++matching;
        } else if (mode >= 3 && camera->nPriority == NWorld::PR_UNIT_DIED_BEAUTY && camera->pUnit == target) {
            Require(camera->bUseSloMo && camera->fSloMoIncrProbability == (mode == 3 ? 1.f : 2.5f),
                "football corpse push applied the original weak and strong coefficients in reverse");
            ++matching;
        }
    }
    Require(matching == 1, "native attack did not emit exactly one camera request for the consequence");
}

void RecordActionCosts(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    auto* mission = actor->GetUnitRPG();
    struct CostCase { NRPG::EAction action; int id; };
    constexpr CostCase authoredCosts[] = {
        {NRPG::AC_TAKE_CORPSE, 1}, {NRPG::AC_TRAP_OBJECT, 2}, {NRPG::AC_DISARM_TRAP, 3},
        {NRPG::AC_DISARM_MINE, 4}, {NRPG::AC_APPROACH_CANNON, 6}, {NRPG::AC_ENTER_PK, 7}, {NRPG::AC_LEAVE_PK, 8},
    };
    for (const auto& entry : authoredCosts) {
        auto* record = NDb::GetRPGAP(entry.id);
        Require(IsValid(record) && record->nAP >= 0, "AP fixture is missing an authored cost record");
        record->nAP += 3;
        Require(mission->GetActionAP(NAI::WALK, entry.action) == record->nAP, "native action ignored its loaded AP record");
    }

    Require(mission->GetActionAP(NAI::WALK, NRPG::AC_OPEN_CLOSE) == 4 &&
        mission->GetActionAP(NAI::WALK, NRPG::AC_LADDER) == 2 &&
        mission->GetActionAP(NAI::WALK, NRPG::AC_POSE_CROUCH) == 4 &&
        mission->GetActionAP(NAI::WALK, NRPG::AC_MOVE_SIDE) == 4 &&
        mission->GetActionAP(NAI::WALK, NRPG::AC_MOVE_DIAGONAL) == 6,
        "stock fixed and movement coefficient controls changed");

    world->GivePlayerTurn(actor->GetTBSPlayer());
    mission->StartNewTurn(actor->GetPosition().GetCP());
    const int before = actor->GetAP();
    actor->DoAction(NRPG::AC_TRAP_OBJECT);
    Require(actor->GetAP() == before - NDb::GetRPGAP(2)->nAP,
        "paid native interaction ignored its loaded AP record");
}

void CombatActionPractice(const char* databasePath, const char* resourcePath, bool movement)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    auto* mission = actor->GetUnitRPG();
    auto* unit = mission->GetRPGUnit();
    world->GivePlayerTurn(actor->GetTBSPlayer());
    mission->StartNewTurn(actor->GetPosition().GetCP());
    unit->fXP = 1000.f;
    auto& skill = unit->Skills(movement ? NDb::ST_AP : NDb::ST_BURST);
    skill.SetXPPart(0);
    skill.SetProgress(0.f);
    const auto practice = [&] { return skill.GetXPPart() + skill.GetProgress(); };
    const float initial = practice();
    if (movement) {
        actor->DoAction(NRPG::AC_MOVE_SIDE);
        const float afterSideStep = practice();
        Require(afterSideStep > initial, "side step failed to practice the native AP skill");
        const int ap = actor->GetAP();
        const int cost = actor->GetActionAP(NRPG::AC_MOVE_DIAGONAL);
        actor->DoAction(NRPG::AC_MOVE_DIAGONAL);
        Require(actor->GetAP() == ap - cost, "diagonal movement changed its native AP cost");
        Require(practice() == afterSideStep, "diagonal movement incorrectly trained the native AP skill");
        return;
    }
    actor->DoAction(NRPG::AC_BURST);
    const float first = practice();
    Require(first > initial, "first burst action did not practice the native burst skill");
    actor->DoAction(NRPG::AC_BURST);
    Require(practice() == first, "a consecutive bullet trained the native burst skill again");
    actor->DoAction(NRPG::AC_END_SHOOT);
    actor->DoAction(NRPG::AC_BURST);
    Require(practice() > first, "the next burst did not resume the native skill practice");
}

void CriticalLifetime()
{
    CObj<NRPG::CCritical> timed = NRPG::CreateCritical(NRPG::SCritical(NDb::CL_ANY, NDb::C_MOTIONLESS, 2));
    CObj<NRPG::CCritical> permanent = NRPG::CreateCritical(NRPG::SCritical(NDb::CL_ANY, NDb::C_MOTIONLESS));
    Require(timed->NextTurn() && timed->GetRemainingTime() == 1,
        "duration-two critical did not survive its first turn");
    Require(!timed->NextTurn() && timed->GetRemainingTime() == 0 && permanent->NextTurn(),
        "temporary critical persisted through its expiry turn or the permanent one expired");
}

void CriticalHealthAndSession(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    auto* mission = actor->GetUnitRPG();
    auto* unit = mission->GetRPGUnit();
    if (mode == 0) {
        unit->Skills(NDb::ST_VP).SetConst(100);
        unit->Skills(NDb::ST_VP).Modify(-10);
        CObj<NRPG::CCritical> wounds = NRPG::CreateCritical(NRPG::SCritical(NDb::CL_ANY, NDb::C_VP));
        Require(mission->GetTotalVP() == 90 && !wounds->SetModifiers(unit, mission),
            "ordinary wound control unexpectedly has a health penalty");
        unit->nHealedVP = -50;
        Require(mission->GetTotalVP() == 90 && !wounds->SetModifiers(unit, mission),
            "a negative saved bandage value reduced effective wound health");
        return;
    }
    if (mode == 1) {
        unit->Skills(NDb::ST_VP).SetConst(100);
        unit->Skills(NDb::ST_VP).Modify(-20);
        unit->nHealedVP = 9;
        Require(mission->GetTotalVP() == 89, "critical death fixture does not have bandaged health");
        mission->ApplyCritical(NRPG::SCritical(NDb::CL_HEAD, NDb::C_DEATH));
        Require(mission->GetTotalVP() == 0, "death critical left bandaged health alive");
        return;
    }

    auto* tracker = dynamic_cast<NRPG::CUnitMissionForMedals*>(mission);
    Require(tracker && tracker->criticalHits.empty() && tracker->hitInSession.empty(),
        "critical hit fixture did not start with an empty native attack session");
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    for (const auto& other : units) {
        if (!IsValid(other) || !other->CanFight() || other->IsEmptyPK() || other->IsWearingPK() ||
            actor->GetDiplomacyState(other) != NDb::DS_ENEMY)
            continue;
        auto* target = other->GetUnitRPG();
        NRPG::CAttackPortion attack(100000, 0, 0.f, 5, 5, 100, 100, mission, target);
        attack.bAlwaysHumanCritical = true;
        attack.rTtrajectory.ptOrigin = actor->GetPosition().GetCP();
        attack.rTtrajectory.ptDir = CVec3(1, 0, 0);
        GlobalGameRandom().SeedForHarness(0x919);
        other->ProcessAttack(world, NAI::HL_BODY, &attack, attack.rTtrajectory.ptDir, target->GetRPGArmor());
        list<CPtr<NRPG::ICriticalInfo>> criticals;
        target->GetCriticalsList(&criticals);
        Require(std::any_of(criticals.begin(), criticals.end(), [](const auto& critical) {
            return IsValid(critical) && critical->GetCriticalType() != NDb::C_VP;
        }), "native attack did not create a real critical injury");
        Require(tracker->hitInSession.size() == 1 && tracker->hitInSession.front().GetPtr() == target &&
            tracker->criticalHits.size() == 1 && tracker->criticalHits.front().GetPtr() == target,
            "native critical injury failed to record its recipient in the attacker's active session");
        return;
    }
    Require(false, "critical hit fixture has no enemy receiver");
}

void CorpseDensity(const char* databasePath, const char* resourcePath, bool crowded)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* anchor = MovementPolicyActor(world);
    const auto position = anchor->GetPosition().pos.p;
    vector<CObj<NWorld::CUnitServer>> bodies;
    const int count = crowded ? 17 : 15;
    auto add = [&](bool clue, const string& name) {
        auto* unit = world->AddUnitInGame(position, NRPG::CreateUnit(NDb::GetPers(103)), anchor->GetTBSPlayer(), name);
        Require(IsValid(unit), "corpse density fixture could not add a unit to the native world");
        unit->nClueCount = clue ? 1 : 0;
        return unit;
    };
    for (int i = 0; i < count; ++i) {
        auto* unit = add(false, "CorpseDensity" + std::to_string(i));
        unit->GetUnitRPG()->InitAsCorpse(true);
        unit->Die();
        unit->tDeathTime = 1000 + i;
        unit->SetPosition(anchor->GetPosition());
        bodies.emplace_back(unit);
    }
    auto* clue = add(true, "ProtectedDensityClue");
    clue->GetUnitRPG()->InitAsCorpse(true);
    clue->Die();
    clue->tDeathTime = 10;
    clue->SetPosition(anchor->GetPosition());
    auto* unconscious = add(false, "ProtectedDensityUnconscious");
    unconscious->GetUnitRPG()->InitAsCorpse(false);
    unconscious->SetState(new NWorld::CUnitStateUnconscious(unconscious));
    unconscious->tDeathTime = 5;
    unconscious->SetPosition(anchor->GetPosition());
    Require(clue->IsDead() && clue->IsClueUnit() && unconscious->IsUnconscious() && !unconscious->IsDead() && anchor->CanFight(),
        "native corpse density fixture lacks living or protected-body controls");

    for (int pass = 0; pass < 2; ++pass) {
        world->UpdateVisible(true);
        for (int i = 0; i < count; ++i)
            Require(bodies[i]->IsDead() && bodies[i]->IsAddedToVisitor() == (i >= count - 15),
                "native visibility refresh failed to keep exactly the fifteen newest ordinary corpses");
        Require(clue->IsAddedToVisitor() && unconscious->IsAddedToVisitor() && anchor->IsAddedToVisitor(),
            "corpse density cleanup hid a living unit, unconscious unit or quest clue");
    }
}

void PathCommandGoal(const char* databasePath, const char* resourcePath, bool approximate)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    auto* network = dynamic_cast<NAI::CPathNetwork*>(world->GetPathNetwork());
    Require(IsValid(network), "path command fixture has no native path network");
    const auto start = actor->GetPosition();
    const auto origin = start.pos.p;
    const auto* layer = network->GetLayer(origin.GetLayer());
    const int ap = actor->GetAP();
    for (int dy = -6; dy <= 6; ++dy) {
        for (int dx = -6; dx <= 6; ++dx) {
            const int x = int(origin.GetX()) + dx, y = int(origin.GetY()) + dy;
            if (dx * dx + dy * dy < 9 || x <= 0 || y <= 0 ||
                x >= layer->tiles.GetXSize() - 1 || y >= layer->tiles.GetYSize() - 1)
                continue;
            auto destination = origin;
            destination.SetXY(x, y);
            if (network->GetPassability(destination) != NAI::AIP_NOT_PASSABLE)
                continue;
            const NAI::SPosition target(destination, network);
            CObj<NWorld::CCmdPath> command = new NWorld::CCmdPath(target, NAI::PF_USE_POSEDIR);
            const vector<NAI::SPathPlace> goals{destination};
            CObj<NAI::CPath> fallback = NWorld::FindPath(network, actor, origin, goals, nullptr, true,
                command->eParams, actor->IsStrafing(), true);
            CObj<NAI::CPath> exact = NWorld::FindPath(network, actor, origin, goals, nullptr, true,
                command->eParams, actor->IsStrafing(), false);
            if (!IsValid(fallback) || IsValid(exact))
                continue;
            command->bCanFindNotExact = approximate;
            NWorld::EUnitCommandResult result = NWorld::UCR_UNAVAILABLE;
            CObj<NWorld::CCommandExecute> action = actor->CreateExecutor(command, &result);
            if (approximate)
                Require(action && result == NWorld::UCR_OK, "explicit approximate path command lost its reachable fallback");
            else
                Require(!action && result == NWorld::UCR_PATH_NOT_FOUND, "exact path command accepted a nearby tile for a blocked goal");
            Require(actor->GetPosition() == start && actor->GetAP() == ap, "path command validation moved the unit or spent AP");
            return;
        }
    }
    Require(false, "native path command fixture lacks a blocked goal with a reachable approximation");
}

void DifficultySkillScaling()
{
    CObj<NRPG::CDynamicSkill> reduced = new NRPG::CDynamicSkill(27, 20);
    reduced->ScaleForDifficulty(0.8f);
    Require(int(*reduced) == 21 && reduced->GetMaxValue() == 21 && reduced->GetXPPart() == 7,
        "AI difficulty rounded up a fractional skill cap");

    CObj<NRPG::CDynamicSkill> increased = new NRPG::CDynamicSkill(27, 20);
    increased->ScaleForDifficulty(1.25f);
    Require(int(*increased) == 27 && increased->GetMaxValue() == 33 && increased->GetXPPart() == 7,
        "raising the difficulty cap rounded up or increased the unit's current value");
}

void PersonaSkillInitialization(const char* databasePath)
{
    CFileStream database;
    database.OpenRead(databasePath);
    NDatabase::Serialize(database, CStructureSaver::READ);
    auto* persona = NDb::GetPers(103);
    Require(IsValid(persona) && IsValid(persona->pBaseValue) && IsValid(persona->pClass),
        "persona initialization fixture lacks an authored class and base record");
    auto* authored = persona->pBaseValue.GetPtr();
    authored->nBaseXP = 42;
    authored->skills[NDb::ST_STR] = 12;
    authored->skills[NDb::ST_DEX] = 9;
    authored->skills[NDb::ST_INT] = 8;
    authored->skills[NDb::ST_SHOOTING] = 17;
    authored->skills[NDb::ST_ENGINEERING] = 0;
    authored->skills[NDb::ST_VP] = 111;
    authored->skills[NDb::ST_AP] = 43;
    CObj<NRPG::IUnitMission> mission = NRPG::CreateUnit(persona);
    auto* unit = mission->GetRPGUnit();
    Require(unit->fXP == 42.f && int(unit->Skills(NDb::ST_SHOOTING)) == 17 &&
        unit->Skills(NDb::ST_SHOOTING).GetXPPart() == -12,
        "explicit persona skill was clamped to its derived base instead of keeping the authored value");
    auto& engineering = unit->Skills(NDb::ST_ENGINEERING);
    Require(int(engineering) == 25 + unit->GetSkillCap(NDb::ST_ENGINEERING, 42.f),
        "an empty persona skill did not derive from attributes and class XP");
    auto& hp = unit->Skills(NDb::ST_VP);
    auto& ap = unit->Skills(NDb::ST_AP);
    Require(int(hp) == 111 && hp.GetMaxValue() == 222 && int(ap) == 43 && ap.GetMaxValue() == 86,
        "authored expendable cells did not keep their original live value and independently derived cap");
    hp.Modify(-10);
    ap.Modify(-4);
    unit->UpdateSkills();
    Require(int(hp) == 101 && int(ap) == 39 && int(unit->Skills(NDb::ST_SHOOTING)) == 17,
        "updating derived attributes restored spent AP or lost an explicit skill adjustment");
}

void TakePerkDuringTreatment(const char* databasePath, const char* resourcePath)
{
    using namespace NWorld;
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    world->GivePlayerTurn(actor->GetTBSPlayer());
    auto* mission = actor->GetUnitRPG();
    auto* unit = mission->GetRPGUnit();
    auto* inventory = mission->GetInventory();
    auto* record = NDatabase::GetTable<NDb::CRPGFirstAid>()->GetRecord(1);
    Require(record && record->effect == NDb::FAE_NORMAL, "fixture lacks the ordinary first-aid kit");
    CObj<NRPG::CFirstAidItem> kit = new NRPG::CFirstAidItem(record);
    if (inventory->Get(NDb::SLOT_1))
        inventory->TakeOff(NDb::SLOT_1);
    Require(inventory->Equip(NDb::SLOT_1, kit) && inventory->Activate(NDb::SLOT_1),
        "fixture could not ready the first-aid kit");
    actor->animator.SetActiveItem(true);
    actor->animator.SetWeaponAnimation(mission->GetWeaponType());
    auto& hp = unit->Skills(NDb::ST_VP);
    hp.SetValue(hp.GetMaxValue() / 2);
    mission->ApplyCritical(NRPG::SCritical(NDb::CL_ANY, NDb::C_VP));
    world->GetAIMap()->Sync();

    auto* perks = unit->GetPerksTree();
    perks->AddPerkPoints(1);
    vector<CPtr<NRPG::CPerk>> available;
    perks->GetAvailablePerks(&available);
    Require(!available.empty(), "fixture has no purchasable perk");
    const int id = available.front()->GetDBPerk()->GetRecordID();
    const int points = perks->GetPerkPoints();
    CObj<CCmdTakePerk> purchase = new CCmdTakePerk(id);
    EUnitCommandResult result = UCR_UNAVAILABLE;
    CObj<CCommandExecute> order = actor->CreateExecutor(purchase, &result);
    Require(order && result == UCR_OK && !unit->HasPerk(id), "idle unit cannot validate its available perk");

    CObj<CExecHeal> treatment = new CExecHeal(actor, actor);
    Require(treatment->CanDoIt(actor->GetPosition()) == UCR_OK, "fixture cannot begin treating its wound");
    treatment->Run();
    treatment->AnimationFinished();
    Require(mission->HasCritical(NDb::C_PATIENT), "fixture did not remain in the treatment state");
    const int ap = actor->GetAP();
    const int doses = kit->GetIncQuantity();
    order = actor->CreateExecutor(purchase, &result);
    Require(order && result == UCR_OK, "active treatment blocked an available perk purchase");
    order->Run();
    Require(unit->HasPerk(id) && perks->GetPerkPoints() == points - 1 && actor->GetAP() == ap &&
        kit->GetIncQuantity() == doses && mission->HasCritical(NDb::C_PATIENT),
        "purchasing a perk did not spend precisely one point or interrupted the treatment");
    order = actor->CreateExecutor(purchase, &result);
    Require(!order && result == UCR_GENERAL_FAILURE, "treatment bypassed ordinary perk eligibility");
}

void TakePKAdaptation(const char* databasePath, const char* resourcePath, bool scriptGrant)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    auto* mission = actor->GetUnitRPG();
    auto* rpg = mission->GetRPGUnit();
    auto* tree = rpg->GetPerksTree();
    constexpr int adaptation = 0x1d;
    auto* perk = NDb::GetDBPerk(adaptation);
    Require(IsValid(perk) && IsValid(tree), "PK adaptation needs the native perk record and tree");
    unordered_map<int, CObj<NRPG::CPerk>> perks{{adaptation, new NRPG::CPerk(perk)}};
    CMemoryStream fields;
    { CStructureSaver writer(fields, CStructureSaver::WRITE); writer.Add(2, &perks); }
    fields.Seek(0);
    { CStructureSaver reader(fields, CStructureSaver::READ); static_cast<CObjectBase*>(tree)->operator&(reader); }
    tree->AddPerkPoints(1);
    const int points = tree->GetPerkPoints();

    CObj<NDb::CRPGBaseValue> modifiers = new NDb::CRPGBaseValue;
    modifiers->skills[NDb::ST_SHOOTING] = -12;
    modifiers->skills[NDb::ST_MELEE] = 7;
    CObj<NDb::CPanzerklein> suit = new NDb::CPanzerklein;
    suit->pChangeValues = modifiers;
    CObj<NRPG::CDynamicSkill> hullVP = new NRPG::CDynamicSkill(110, 100);
    auto& shooting = rpg->Skills(NDb::ST_SHOOTING);
    auto& melee = rpg->Skills(NDb::ST_MELEE);
    shooting.SetConst(60);
    shooting.FreezeToMax(true);
    melee.SetConst(45);
    mission->SetPanzerklein(suit, hullVP, nullptr);
    Require(int(shooting) == 48 && int(melee) == 52 && !mission->HasPerk(adaptation),
        "native suit failed to install its negative and positive modifiers");

    if (scriptGrant) {
        auto* script = world->GetOwnScript();
        Require(IsValid(script), "PK adaptation fixture lacks the active Lua state");
        NScript::luaPushCPtr(script->GetState(), actor);
        script->SetGlobal("TestPKPilot");
        Require(script->DoString("UnitTakePerk(TestPKPilot,29)") == 0,
            "native Lua could not grant the adaptation perk");
        world->ExecuteOwnScript();
    } else {
        world->GivePlayerTurn(actor->GetTBSPlayer());
        CObj<NWorld::CCmdTakePerk> purchase = new NWorld::CCmdTakePerk(adaptation);
        NWorld::EUnitCommandResult result = NWorld::UCR_UNAVAILABLE;
        CObj<NWorld::CCommandExecute> order = actor->CreateExecutor(purchase, &result);
        Require(IsValid(order) && result == NWorld::UCR_OK, "native perk purchase was unavailable");
        order->Run();
    }
    Require(mission->HasPerk(adaptation) && tree->GetPerkPoints() == points - 1,
        "live adaptation did not acquire its perk or charged an unexpected cost");
    Require(int(shooting) == 60 && shooting.GetMaxValue() == 60,
        "acquiring adaptation while suited left the suit's current skill penalty active");
    Require(int(melee) == 52 && int(*hullVP) == 110 && mission->GetPanzerklein() == suit,
        "acquiring adaptation removed a positive suit modifier or changed the worn hull");
    mission->SetPanzerklein(nullptr, nullptr, nullptr);
}

void SelectedCriticalTreatmentLog(const char* databasePath)
{
    CFileStream database;
    database.OpenRead(databasePath);
    NDatabase::Serialize(database, CStructureSaver::READ);
    auto* persona = NDb::GetPers(103);
    Require(IsValid(persona), "treatment log fixture lacks an authored patient");
    CObj<NRPG::IUnitMission> patient = NRPG::CreateUnit(persona);
    CObj<NRPG::IUnitMission> control = NRPG::CreateUnit(persona);
    NRPG::SCritical injury(NDb::CL_HEAD, NDb::C_BLEEDING, -1, 2.f, 3);
    NRPG::SCritical separate(NDb::CL_LEGS, NDb::C_BLEEDING, -1, 4.f, 5);
    patient->ApplyCritical(injury);
    patient->ApplyCritical(separate);
    control->ApplyCritical(injury);

    class Capture : public ILogNotify {
        OBJECT_NOCOPY_METHODS(Capture);
    public:
        vector<wstring> cured;
        void OnAddConsoleLine(const SConsoleLine& line) override {
            if (line.eType == STREAM_RPG && line.szText.find(L"Cured:") != wstring::npos)
                cured.push_back(line.szText);
        }
    };
    CObj<Capture> log = new Capture;
    SetLogNotify(log);
    struct RestoreNotify { ~RestoreNotify() { SetLogNotify(nullptr); } } restore;
    Require(control->HealCriticals(3, true) == 3 && log->cured.size() == 1,
        "the ordinary critical treatment control did not log its cure");
    const auto expected = log->cured.front();
    log->cured.clear();
    const auto choice = patient->TryHealCritical(3, true);
    Require(choice.eCritical == NDb::C_BLEEDING && choice.eCl == NDb::CL_HEAD && choice.nDC == 3,
        "treatment did not select the intended head injury");
    Require(patient->HealCritical(choice) == 3 && patient->TryHealCritical(5, true).eCl == NDb::CL_LEGS,
        "treatment changed the result or removed the separate leg injury");
    Require(log->cured.size() == 1 && log->cured.front() == expected,
        "targeted treatment did not log the cured injury with its location and difficulty");
    Require(patient->HealCritical(choice) == 0 && log->cured.size() == 1,
        "targeted treatment logged a cure when the requested injury was absent");
}

void PanzerkleinRegenerationBleeding(const char* databasePath)
{
    CFileStream database;
    database.OpenRead(databasePath);
    NDatabase::Serialize(database, CStructureSaver::READ);
    auto* persona = NDb::GetPers(103);
    Require(IsValid(persona), "PK regeneration fixture lacks an authored pilot");
    CObj<NRPG::IUnitMission> mission = NRPG::CreateUnit(persona);
    auto& hp = mission->GetRPGUnit()->Skills(NDb::ST_VP);
    hp.SetValue(hp.GetMaxValue() - 10);

    CObj<NDb::CPanzerklein> suit = new NDb::CPanzerklein;
    suit->fRegenerationValue = 4.f;
    suit->bSingleSlot = false;
    CObj<NRPG::CDynamicSkill> shell = new NRPG::CDynamicSkill(100, 100);
    mission->SetPanzerklein(suit, shell, nullptr);
    mission->ApplyCritical(NRPG::SCritical(NDb::CL_HEAD, NDb::C_BLEEDING, -1, 2.f, NRPG::N_MAX_DC));
    mission->ApplyCritical(NRPG::SCritical(NDb::CL_LEGS, NDb::C_BLEEDING, -1, 2.f, NRPG::N_MAX_DC + 1));
    const auto first = mission->TryHealCritical(NRPG::N_MAX_DC, false);
    Require(first.eCl == NDb::CL_HEAD && first.nDC == NRPG::N_MAX_DC,
        "fixture did not retain bleeding at the normal difficulty limit");

    int bleeding = -1;
    mission->DoRegenerations(nullptr, &bleeding);
    Require(mission->GetHealedVP() == 4 && int(*shell) == 100 && bleeding > 0,
        "regeneration did not calculate bleeding and heal the pilot as before");
    Require(mission->TryHealCritical(NRPG::N_MAX_DC, false).eCritical == NDb::C_NONE,
        "regeneration did not cure bleeding at the normal difficulty limit");
    const auto remaining = mission->TryHealCritical(NRPG::N_MAX_DC + 1, false);
    Require(remaining.eCritical == NDb::C_BLEEDING && remaining.eCl == NDb::CL_LEGS && remaining.nDC == NRPG::N_MAX_DC + 1,
        "regeneration bypassed the critical difficulty limit for bleeding");
}

static void LookActionPointCost(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    world->GivePlayerTurn(actor->GetTBSPlayer());
    const auto original = actor->GetPosition();
    const int ap = actor->GetAP();
    const int rotatePrice = actor->GetActionAP(NRPG::AC_ROTATE);
    Require(rotatePrice > 0 && ap >= rotatePrice, "look test requires a priced turn and sufficient AP");
    auto turned = original.pos;
    turned.p.SetDirection((turned.p.GetDirection() + 2) & 7);
    int start = -1, total = -1;
    CObj<NWorld::CCmdLook> change = new NWorld::CCmdLook(turned);
    Require(actor->CanDo(change, &start, &total) == NWorld::UCR_OK && total >= rotatePrice,
        "a real change of facing must have a rotation cost");

    CObj<NWorld::CCmdLook> same = new NWorld::CCmdLook(original.pos);
    Require(actor->CanDo(same, &start, &total) == NWorld::UCR_OK,
        "the fixture did not prepare a valid unchanged-facing look order");
    Require(total == 0, "an unchanged-facing look order charges AP");
    Require(actor->GetAP() == ap && actor->GetPosition() == original, "querying look cost changed the actor");
}

void ForcedActionReplacement(const char* databasePath, const char* resourcePath, bool stale)
{
    using namespace NWorld;
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    world->GivePlayerTurn(actor->GetTBSPlayer());
    const auto previousPose = actor->GetWishPose();
    const auto desiredPose = previousPose == NAI::CROUCH ? NAI::WALK : NAI::CROUCH;
    const auto submit = [&] {
        actor->Do(new CCmdSetCommand(actor, new CCmdWishPose(desiredPose)));
        if (actor->HasCommand())
            actor->Do(new CCmdSetCommand(actor, new CCmdContinue));
    };
    const auto current = [&] {
        CStructureNetworkContext refs;
        auto fields = BorrowedObjectFields(actor, &refs);
        CObj<CCommandExecute> executor;
        bool forced = false;
        CStructureSaver reader(fields, CStructureSaver::READ, &refs);
        reader.Add(7, &executor);
        reader.Add(12, &forced);
        return std::make_pair(executor, forced);
    };
    Require(!current().first && !current().second, "fixture starts with an existing command");
    if (stale) {
        bool forced = true;
        CMemoryStream fields;
        { CStructureSaver writer(fields, CStructureSaver::WRITE); writer.Add(12, &forced); }
        fields.Seek(0);
        { CStructureSaver reader(fields, CStructureSaver::READ); static_cast<CObjectBase*>(actor)->operator&(reader); }
        Require(!current().first && current().second, "legacy state fixture did not restore the orphaned latch");
    } else {
        Require(IsValid(NDb::GetAnimation(4437)), "fixture lacks the authored animation");
        CObj<CExecPlayAnimation> animation = new CExecPlayAnimation(actor, 4437, false);
        actor->RunCriticalExecutor(animation);
        Require(current().first == animation && current().second && actor->IsPerformingAction(),
            "the forced animation could not start");
        submit();
        Require(current().first == animation && current().second && actor->GetWishPose() == previousPose,
            "an ordinary command replaced the running forced action");
        world->GetTime()->Set(actor->animator.GetTimeEnd());
        actor->Segment();
    }
    submit();
    Require(actor->GetWishPose() == desiredPose && !current().second,
        "the forced-action flag blocked or outlived the next ordinary command");
}

void FallDamageMinimum(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    auto* mission = actor->GetUnitRPG();
    auto expectedRandom = GlobalGameRandom();
    int expected = 0;
    for (int n = 0; n < 3; ++n)
        expected += expectedRandom.Get(0, 25);
    Require(mission->GetFallDamage(4.8f) == Max(2, expected), "the ordinary fall changed its three damage rolls");
    auto actualRandom = GlobalGameRandom();
    Require(actualRandom.Get() == expectedRandom.Get(), "the ordinary fall changed the shared RNG consumption");

    const int health = mission->GetTotalVP();
    actor->FallFromHigh(2.8f);
    Require(mission->GetTotalVP() == health, "a nonqualifying fall inflicted damage");
    expectedRandom = GlobalGameRandom();
    Require(mission->GetFallDamage(2.81f) == 2, "a qualifying fall did not impose the minimum damage");
    actualRandom = GlobalGameRandom();
    Require(actualRandom.Get() == expectedRandom.Get(), "a zero-range damage roll advanced the RNG");
    actor->FallFromHigh(2.81f);
    Require(mission->GetTotalVP() < health, "the minimum fall did not reach normal unit damage");
}

void RealTimeTurnReset(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    auto* mission = actor->GetUnitRPG();
    actor->OnTBSEvent(NWorld::TBS_START_NEW_TURN);
    actor->OnTBSEvent(NWorld::TBS_START_NEW_TURN);
    Require(!mission->IsFirstTurn(), "fixture did not advance the unit turn counter");
    const int ap = actor->GetAP();
    mission->SpendAP(1);
    Require(actor->GetAP() == ap - 1, "fixture could not exercise the usual AP reset");
    actor->OnTBSEvent(NWorld::TBS_START_REAL_TIME);
    Require(actor->GetAP() == ap, "entering real time failed to reset ordinary AP accounting");
    Require(mission->IsFirstTurn(), "entering real time kept the previous encounter's turn counter");
    actor->OnTBSEvent(NWorld::TBS_START_NEW_TURN);
    Require(mission->IsFirstTurn(), "the new encounter did not get its first turn");
    actor->OnTBSEvent(NWorld::TBS_START_NEW_TURN);
    Require(!mission->IsFirstTurn(), "the new encounter did not advance the normal turn counter");
}

static void WishPoseStrafe(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    world->GivePlayerTurn(actor->GetTBSPlayer());
    const auto position = actor->GetPosition();
    for (auto pose : {NAI::WALK, NAI::CROUCH, NAI::RUN, NAI::CRAWL}) {
        actor->SetStrafe(true);
        CObj<NWorld::CCmdWishPose> cmd = new NWorld::CCmdWishPose(pose);
        NWorld::EUnitCommandResult result = NWorld::UCR_UNAVAILABLE;
        CObj<NWorld::CCommandExecute> order = actor->CreateExecutor(cmd, &result);
        Require(order && result == NWorld::UCR_OK, "the ordinary wish-pose command was unavailable");
        order->Run();
        auto expectedPosition = position;
        expectedPosition.bRun = pose == NAI::RUN;
        Require(actor->GetWishPose() == pose && actor->GetPosition() == expectedPosition,
            "a wish-pose order failed to update the desired movement mode");
        Require(actor->IsStrafing() == (pose == NAI::WALK || pose == NAI::CROUCH),
            "the wish-pose executor applied the wrong strafe policy");
    }
}

static void HideWithEmptyRosterSlot(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    actor->EnableHide();
    CObj<NWorld::CCmdHide> hide = new NWorld::CCmdHide;
    NWorld::EUnitCommandResult result = NWorld::UCR_UNAVAILABLE;
    CObj<NWorld::CCommandExecute> ordinary = NWorld::CreateExecutor(actor, hide, &result);
    Require(ordinary && result == NWorld::UCR_OK, "the ordinary hide order was ineligible before adding the empty slot");
    vector<CPtr<NWorld::CPlayer>> players;
    world->GetPlayersList(&players);
    for (auto opponent : players) {
        if (!IsValid(opponent) || opponent == actor->GetTBSPlayer()) continue;
        opponent->AddUnit(nullptr);
        CObj<NWorld::CCommandExecute> withEmpty = NWorld::CreateExecutor(actor, hide, &result);
        opponent->RemoveUnit(nullptr);
        Require(withEmpty && result == NWorld::UCR_OK, "an empty opposing roster slot blocked the hide order");
        return;
    }
    Require(false, "hide fixture lacks an opposing roster");
}

static void NormalStateCommandLifetime(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    const auto initial = actor->GetWishPose();
    const auto wanted = initial == NAI::CROUCH ? NAI::WALK : NAI::CROUCH;
    const auto position = actor->GetPosition();
    const int ap = actor->GetAP();
    NWorld::EUnitCommandResult result = NWorld::UCR_UNAVAILABLE;
    CObj<NWorld::CCommandExecute> executor = actor->CreateExecutor(new NWorld::CCmdWishPose(wanted), &result);
    Require(executor && result == NWorld::UCR_OK, "normal-state validation released a newly issued native command");
    Require(actor->GetWishPose() == initial && actor->GetAP() == ap && actor->GetPosition() == position,
        "creating a pose executor changed unit state");
    executor->Run();
    Require(actor->GetWishPose() == wanted, "the retained command lost its requested pose");
}

struct LadderDescentFixture
{
    CObj<NRPG::CGlobalGame> game;
    CObj<NWorld::CWorld> world;
    NWorld::CUnitServer* actor;
    NAI::SUnitPosition approach, ledge, upperRung, lowerRung, bottom;
    bool realClimb = false;

    LadderDescentFixture(const char* databasePath, const char* resourcePath)
        : world(FixtureWorld(databasePath, resourcePath, true, &game, 4517)),
          actor(MovementPolicyActor(world))
    {
        auto* network = dynamic_cast<NAI::CPathNetwork*>(world->GetPathNetwork());
        Require(network, "ladder descent fixture lacks the mission path network");
        for (int layer = 0; layer < network->GetNumLayers(); ++layer) {
            const auto& ladders = network->GetLayer(layer)->ladders;
            for (size_t index = 0; index < ladders.size(); ++index) {
                const auto& ladder = ladders[index];
                if (ladder.GetHeight() < 5 || ladder.placeOnTop.IsFinal() || ladder.placeOnBottom.IsFinal() ||
                    !ladder.placeOnTop.IsIntegral() || !ladder.placeOnBottom.IsIntegral())
                    continue;
                auto upper = ladder.placeOnTop;
                auto lower = ladder.placeOnBottom;
                upper.SetPose(NAI::CM_INACTIVE);
                lower.SetPose(NAI::CM_STAND);
                NAI::SPathPlace first(index, ladder.GetHeight() - 4, layer,
                    (4 + 2 * int(ladder.eDir)) & 7, NAI::CM_STAND, 0);
                upper.SetDirection(first.GetDirection());
                first.SetIntegral(0);
                auto last = first;
                last.SetY(0);
                if (!network->IsPassable(upper) || !network->IsPassable(lower) ||
                    !network->IsPassable(first) || !network->IsPassable(last) ||
                    NAI::GetTransitionType(network, upper, first) != NAI::TT_LADDER_UP ||
                    NAI::GetTransitionType(network, last, lower) != NAI::TT_LADDER_DOWN)
                    continue;
                vector<NAI::SPathPlace> approaches;
                network->GetNearPlaces(SSphere(network->GetCP(upper), 2.f), &approaches, true);
                for (auto candidate : approaches) {
                    candidate.SetPose(NAI::CM_CROUCH);
                    candidate.SetDirection(upper.GetDirection());
                    if (candidate.GetLayer() != upper.GetLayer() || !network->IsPassable(candidate))
                        continue;
                    const auto transition = NAI::GetTransitionType(network, candidate, upper);
                    realClimb = transition >= NAI::TT_CLIMB_1 && transition <= NAI::TT_CLIMB_4;
                    if (!realClimb && transition != NAI::TT_MOVE && transition != NAI::TT_MOVE_DIAGONAL)
                        continue;
                    approach.pos = NAI::SPosition(candidate, network);
                    ledge.pos = NAI::SPosition(upper, network);
                    upperRung.pos = NAI::SPosition(first, network);
                    lowerRung.pos = NAI::SPosition(last, network);
                    bottom.pos = NAI::SPosition(lower, network);
                    return;
                }
            }
        }
        Require(false, "ladder descent fixture lacks a usable authored ladder");
    }

    void Enter()
    {
        auto& animation = actor->animator;
        Require(animation.CanActivateItem(), "ordinary standing actor cannot activate an item");
        animation.Climb(approach, ledge, realClimb);
        Require(!animation.CanActivateItem(), "climb approach did not enter the inactive animation pose");
        animation.EnterLadder(ledge, upperRung, false);
        Require(!animation.CanActivateItem(), "actor can activate an item while still on the ladder");
    }

    void Ascend()
    {
        auto& animation = actor->animator;
        animation.EnterLadder(bottom, lowerRung, true);
        auto rung = lowerRung;
        while (rung.pos.p.GetLadderStep() < upperRung.pos.p.GetLadderStep()) {
            auto next = rung;
            next.pos.p.SetY(rung.pos.p.GetLadderStep() + 1);
            Require(world->GetPathNetwork()->IsPassable(next.pos.p), "ascent crossed an unavailable rung");
            animation.MoveLadder(rung, next);
            rung = next;
        }
        animation.LeaveLadder(rung, ledge, true);
    }
};

void LadderDescentItemActivation(const char* databasePath, const char* resourcePath, int mode)
{
    LadderDescentFixture fixture(databasePath, resourcePath);
    auto* actor = fixture.actor;
    auto& animation = actor->animator;
    if (mode == 3) {
        fixture.Ascend();
        Require(!animation.CanActivateItem(), "leaving the ladder onto an inactive ledge enabled item activation");
        return;
    }
    fixture.Enter();
    if (mode == 1) {
        animation.JumpFromLadder(fixture.upperRung, fixture.bottom);
        Require(animation.CanActivateItem(), "jumping off the ladder left the landing pose inactive");
        return;
    }
    if (mode == 2) {
        auto* inventory = actor->GetUnitRPG()->GetInventory();
        auto* record = NDatabase::GetTable<NDb::CRPGFirstAid>()->GetRecord(1);
        Require(record, "ladder item fixture lacks an authored hand item");
        CObj<NRPG::CFirstAidItem> kit = new NRPG::CFirstAidItem(record);
        for (auto slot : {NDb::SLOT_1, NDb::SLOT_2})
            if (inventory->Get(slot))
                inventory->TakeOff(slot);
        Require(inventory->Equip(NDb::SLOT_1, kit) && inventory->Activate(NDb::SLOT_1) &&
            !inventory->Get(NDb::SLOT_2), "ladder item fixture could not prepare a drawn item and empty slot");
        animation.SetActiveItem(true);
        animation.SetWeaponAnimation(actor->GetUnitRPG()->GetWeaponType());
        actor->SetUndrawItem(false);
        CObj<NWorld::CCmdSetActiveItem> select = new NWorld::CCmdSetActiveItem(NDb::SLOT_2);
        NWorld::EUnitCommandResult result = NWorld::UCR_UNAVAILABLE;
        CObj<NWorld::CCommandExecute> event = NWorld::CreateExecutor(actor, select, &result);
        Require(event, "native empty-slot switch has no executor");
        event->Run();
        Require(inventory->GetActiveSlot() == NDb::SLOT_2 && !animation.CanActivateItem(),
            "inactive slot switch failed to select the empty slot or changed the ladder state");
        Require(!animation.IsActiveItem() && actor->GetUndrawItem(),
            "empty slot retained a drawn item while the actor was on a ladder");
        return;
    }
    auto rung = fixture.upperRung;
    while (rung.pos.p.GetLadderStep() > 0) {
        auto next = rung;
        next.pos.p.SetY(rung.pos.p.GetLadderStep() - 1);
        Require(fixture.world->GetPathNetwork()->IsPassable(next.pos.p), "descent crossed an unavailable rung");
        animation.MoveLadder(rung, next);
        rung = next;
    }
    Require(rung.pos.p == fixture.lowerRung.pos.p && !animation.CanActivateItem(),
        "ladder descent did not reach the lowest rung while keeping item activation blocked");
    animation.LeaveLadder(rung, fixture.bottom, false);
    Require(animation.CanActivateItem(), "descending the ladder left the landing pose inactive");
}

void ForcedFallPose(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    auto& animation = actor->animator;
    auto landing = actor->GetPosition();
    Require(animation.CanActivateItem(), "standing actor cannot activate an item before he falls");
    auto ledge = landing;
    ledge.pos.p.SetPose(NAI::CM_INACTIVE);
    animation.Climb(landing, ledge, false);
    Require(!animation.CanActivateItem(), "fall fixture did not start from an inactive ledge pose");
    const auto previousHeight = landing.GetCP().z + 100.f;
    const STime now = world->GetTime()->GetValue();
    animation.Fall(landing, previousHeight);
    Require(animation.GetTimeEnd() > now + 5000, "forced fall did not run its animated branch");
    Require(animation.CanActivateItem(), "animated fall onto an ordinary tile retained the inactive pose");
    animation.Fall(ledge, previousHeight);
    Require(animation.GetTimeEnd() > now + 5000 && !animation.CanActivateItem(),
        "animated fall onto an inactive ledge enabled item activation");
}

class RetirementProbe : public NWorld::CCommandExecute
{
    OBJECT_NOCOPY_METHODS(RetirementProbe);
public:
    int services = 0;
    int edges = 0;
    RetirementProbe() = default;
    explicit RetirementProbe(NWorld::CUnitServer* actor) : CCommandExecute(actor) {}
    void Run() override { StartAction(pUS->GetWorld(), NORMAL); }
    void Segment() override { ++services; }
    void AnimationFinished() override
    {
        if (++edges == 20)
            Finished();
    }
};

void ExecutorRetirementBudget(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    CObj<RetirementProbe> executor = new RetirementProbe(actor);
    actor->RunCriticalExecutor(executor);
    Require(executor->IsExecuting() && actor->IsPerformingAction(), "native executor probe did not start a forced action");
    actor->Segment();
    Require(executor->services == 1 && executor->edges == 13 && actor->IsPerformingAction(),
        "one world tick repeatedly serviced an executor or exceeded the animation retirement budget");
    actor->Segment();
    Require(executor->services == 2 && executor->edges == 20 && !actor->IsPerformingAction(),
        "the next world tick did not retire the outstanding animation edges");
}

void RebuiltGridSupport(const char* databasePath, const char* resourcePath)
{
    using namespace NAI;
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    auto* network = dynamic_cast<CPathNetwork*>(world->GetPathNetwork());
    const auto start = actor->GetPosition();
    const auto place = start.pos.p;
    const auto point = start.GetCP();
    auto* original = network->GetLayer(place.GetLayer());
    auto& originalCell = original->tiles[place.GetY()][place.GetX()];
    actor->OnTBSEvent(NWorld::TBS_ACTION_FINISH);
    original->pGroup->bFreeze = true;
    const int duplicate = network->CreateLayer(original->tiles.GetXSize(), original->tiles.GetYSize(),
        original->pGroup->ptOrigin, original->pGroup->ptXDir, start.pos.GetFloor(), nullptr);
    auto* rebuilt = network->GetLayer(duplicate);
    rebuilt->pGroup->bFreeze = true;
    auto& replacement = rebuilt->tiles[place.GetY()][place.GetX()];
    replacement = originalCell;
    replacement.nLocks = replacement.nDynLocks = 0;
    replacement.nFlags &= ~TF_HAS_SAME;
    originalCell.nHeight -= GetIHeight(0.5f);
    const auto candidate = GetNearestNativePosition(point, network);
    Require(candidate.IsValid() && candidate.p.GetLayer() == duplicate && fabs(candidate.GetCP() - point) < 0.01f,
        "native remapped support fixture does not resolve the old physical position to another layer");
    const int hp = actor->GetUnitRPG()->GetTotalVP();
    actor->OnTBSEvent(NWorld::TBS_GRID_INFO_UPDATED);
    const auto after = actor->GetPosition();
    Require(after.pos.p.GetLayer() == duplicate && fabs(after.GetCP() - point) < 0.01f,
        "actor fell when the rebuilt navigation layer still contained equivalent support");
    Require(after.GetPose() == start.GetPose() && after.GetDir() == start.GetDir() && actor->GetUnitRPG()->GetTotalVP() == hp,
        "recovering equivalent support changed posture, facing or health");
    actor->OnTBSEvent(NWorld::TBS_GRID_INFO_UPDATED);
    Require(actor->GetPosition() == after && network->IsLocked(after.pos.p),
        "repeating the grid event lost the recovered support or its unit lock");
}

class PlacementWorld : public NWorld::CWorld
{
    OBJECT_NOCOPY_METHODS(PlacementWorld);
public:
    explicit PlacementWorld(NRPG::CGlobalGame* game = nullptr) : CWorld(game) {}
    int visibilityUpdates = 0;

    void UpdateVisible(bool force) override
    {
        ++visibilityUpdates;
        CWorld::UpdateVisible(force);
    }
};

void OrdinaryPlacementAnchor(const char* databasePath, const char* resourcePath, bool anchorBlocked)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game, 810,
        [](NRPG::CGlobalGame* game) -> NWorld::CWorld* { return new PlacementWorld(game); });
    auto* placementWorld = static_cast<PlacementWorld*>(world.GetPtr());
    auto* actor = MovementPolicyActor(world);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    const auto other = std::find_if(units.begin(), units.end(), [&](const auto& unit) {
        return IsValid(unit) && unit.GetPtr() != actor && unit->CanFight() &&
            !unit->IsWearingPK() && !unit->IsEmptyPK();
    });
    Require(other != units.end(), "prone placement fixture lacks a second ordinary unit");
    auto* blocker = other->GetPtr();
    auto* network = world->GetPathNetwork();
    const auto from = actor->GetPosition();
    network->Unlock(actor);
    network->Unlock(blocker);

    NAI::SPathPlace prone, adjacent;
    vector<NAI::SPathPlace> nearby;
    network->GetNearPlaces(SSphere(from.GetCP(), 6.f), &nearby);
    bool found = false;
    for (auto point : nearby) {
        if (!point.IsIntegral() || point.GetLayer() != from.pos.p.GetLayer())
            continue;
        point.SetPose(NAI::CM_LAY);
        point.SetDirection(NAI::RIGHT);
        if (network->GetPassability(point) != NAI::AIP_YES || !network->IsPassable(point))
            continue;
        vector<NAI::SPathPlace> footprint;
        network->GetLockArea(&footprint, point, false);
        for (auto tile : footprint) {
            if (tile.GetLayer() != point.GetLayer() || tile.GetX() == point.GetX())
                continue;
            tile.SetPose(NAI::CM_STAND);
            if (network->GetPassability(tile) == NAI::AIP_YES) {
                prone = point;
                adjacent = tile;
                found = true;
                break;
            }
        }
        if (found)
            break;
    }
    Require(found, "native placement fixture lacks a prone anchor with an open neighboring footprint tile");
    auto position = from;
    position.pos = NAI::SPosition(prone, network);
    actor->animator.PlaceUnit(position);
    actor->SetPosition(position);
    network->Unlock(actor);
    auto blocking = blocker->GetPosition();
    if (anchorBlocked) {
        adjacent = prone;
        adjacent.SetPose(NAI::CM_STAND);
    }
    blocking.pos = NAI::SPosition(adjacent, network);
    blocker->animator.PlaceUnit(blocking);
    blocker->SetPosition(blocking);
    Require(network->GetPassability(prone) == (anchorBlocked ? NAI::AIP_LOCKED : NAI::AIP_YES) &&
        !network->IsPassable(prone), "native fixture failed to lock the intended part of the prone footprint");

    const int before = placementWorld->visibilityUpdates;
    actor->PlaceOnPassablePlace();
    if (anchorBlocked) {
        Require(actor->GetPosition().pos.p.GetBits() != prone.GetBits() && placementWorld->visibilityUpdates > before,
            "native placement kept a prone actor on a locked anchor");
    } else {
        Require(actor->GetPosition() == position && placementWorld->visibilityUpdates == before,
            "native placement repositioned an ordinary unit whose anchor was available");
    }
}

void ManualFirstTurnInterrupt(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    auto* first = actor->GetTBSPlayer();
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    auto candidate = std::find_if(units.begin(), units.end(), [&](const auto& unit) {
        return IsValid(unit) && unit->CanFight() && unit->GetTBSPlayer() != first && unit->GetTBSPlayer() &&
            unit->GetUnitRPG()->GetRPGUnit()->GetPerksTree();
    });
    Require(candidate != units.end(), "first-turn fixture lacks the second player and perk-bearing unit");
    auto* reacting = candidate->GetPtr();
    auto* second = reacting->GetTBSPlayer();
    RestoreSinglePerk(reacting->GetUnitRPG()->GetRPGUnit(), 0x1b);
    Require(reacting->HasAutoFirstTurnInterrupt(), "native unit did not acquire the first-turn interrupt");

    vector<CPtr<NWorld::CPlayer>> players;
    world->GetPlayersList(&players);
    for (const auto& player : players)
        player->SetCommander(new NWorld::CCommander);
    auto& turns = static_cast<NWorld::CWorld::TTBSWorld&>(*world.GetPtr());
    list<NWorld::STBSEvent> empty;
    bool firstTurn = false;
    CMemoryStream fields;
    {
        CStructureSaver writer(fields, CStructureSaver::WRITE);
        writer.Add(2, &empty);
        writer.Add(6, &firstTurn);
        writer.Add(7, &empty);
    }
    fields.Seek(0);
    { CStructureSaver reader(fields, CStructureSaver::READ); turns.operator&(reader); }
    vector<CPtr<NWorld::IPlayer>> interrupts;
    world->GetInterrupts(&interrupts);
    Require(interrupts.empty() && world->IsRealTime(), "first-turn fixture did not enter an empty turn stack");
    first->GetCommander()->Do(new NWorld::CCmdSetCommand(actor,
        new NWorld::CCmdShootTile(actor->GetPosition().GetCP() + CVec3(2.f, 0.f, 0.5f))));
    Require(first->GetCommander()->IsRequestInterrupt(),
        "native commander did not request a turn for its non-skippable order");
    turns.Segment();
    world->GetInterrupts(&interrupts);
    std::printf("native manual first-turn stack=%zu\n", interrupts.size());
    Require(interrupts.size() == 2 && interrupts[0].GetPtr() == first && interrupts[1].GetPtr() == second &&
        world->GetCurrentPlayer() == second && world->IsFirstTurn(),
        "manual first-turn request omitted the opposing unit's automatic interrupt");
}

void DirectionalUnitVisibility(const char* databasePath, const char* resourcePath, int mode)
{
    using namespace NWorld;
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    auto* mission = actor->GetUnitRPG();
    auto* owner = actor->GetTBSPlayer();
    const int ownerID = owner->GetScenarioPlayerID();
    list<CPtr<CUnitServer>> units;
    world->GetUnitsNear(actor->GetPosition().GetEyePosition(), &units,
        world->GetGame()->GetMaxUnitSightDistance(mission->GetRPGUnit()));
    const bool nativeSight = mode >= 2;
    const auto found = std::find_if(units.begin(), units.end(), [&](const auto& candidate) {
        auto* player = IsValid(candidate) ? candidate->GetTBSPlayer() : nullptr;
        return IsValid(player) && player != owner && player->GetScenarioPlayerID() >= 0 &&
            player->GetScenarioPlayerID() != ownerID && candidate->CanFight() &&
            world->GetGame()->CheckVisibility(actor, candidate, true);
    });
    Require(found != units.end(), "native directional visibility fixture lacks its visible or occluded second party");
    auto* target = found->GetPtr();
    if (!nativeSight) {
        auto facing = actor->GetPosition();
        const auto targetDirection = NRPG::GetShootDirection(world->GetPathNetwork(), facing.pos.p, target->GetPosition().GetCP());
        facing.pos.p.SetDirection((targetDirection + 4) & 7);
        actor->SetPosition(facing);
        actor->animator.PlaceUnit(facing);
        Require(!world->GetGame()->CheckVisibility(actor, target, true), "turning away did not block the native visibility probe");
    }
    auto* targetMission = target->GetUnitRPG();
    const int targetID = target->GetTBSPlayer()->GetScenarioPlayerID();
    auto watcherDip = mission->GetDiplomacy();
    auto observedDip = targetMission->GetDiplomacy();
    watcherDip.SetDiplomacyState(targetID, mode == 0 ? NDb::DS_ALLY : mode == 3 ? NDb::DS_ENEMY : NDb::DS_NEUTRAL);
    observedDip.SetDiplomacyState(ownerID, mode == 1 ? NDb::DS_ALLY : NDb::DS_NEUTRAL);
    mission->SetDiplomacy(watcherDip);
    targetMission->SetDiplomacy(observedDip);
    Require(actor->GetDiplomacyState(target) == watcherDip.GetDiplomacyState(targetID) &&
        target->GetDiplomacyState(actor) == observedDip.GetDiplomacyState(ownerID),
        "visibility fixture did not establish asymmetric native diplomacy");
    targetMission->SetHiding(nativeSight);
    if (mode == 3) {
        mission->GetRPGUnit()->Skills(NDb::ST_SPOT).SetConst(0);
        targetMission->GetRPGUnit()->Skills(NDb::ST_STEALTH).SetConst(100);
        const float distance = fabs(actor->GetPosition().GetCP() - target->GetPosition().GetCP()) / FP_GRID_STEP;
        const int probability = mission->GetUnhideProbability(targetMission, distance);
        actor->SetAudible(target, true);
        bool failedRoll = false;
        for (int seed = 0; seed < 128 && !failedRoll; ++seed) {
            GlobalGameRandom().SeedForHarness(seed);
            auto reference = GlobalGameRandom();
            failedRoll = reference.Get(0, 100) >= probability;
        }
        Require(failedRoll && actor->IsUnitAudible(target), "shared spotting fixture did not provide a failed roll and real audibility");
        world->OnNewPlayerFastTurnOrTime(CEventOnNewPlayerFastTurnOrTime(owner));
        Require(!targetMission->IsHiding(), "world spotting sweep discarded the native audible reveal override");
        return;
    }
    SInterruptInfo notices;
    actor->UpdateVisible(&notices);
    Require(actor->IsUnitVisible(target) == (mode == 1),
        "native visibility used the wrong diplomacy direction or exposed a hidden neutral");
    Require(std::none_of(notices.events.begin(), notices.events.end(), [&](const auto& notice) {
        return notice.pWho == actor && notice.pWhom == target;
    }), "neutral or allied contact created a hostile interrupt notice");
}

void OwnerWoundPolicy(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* party = MovementPolicyActor(world);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    const auto enemy = std::find_if(units.begin(), units.end(), [](const auto& unit) {
        return IsValid(unit) && unit->IsAIUnit() && unit->CanFight() && !unit->IsWearingPK() && !unit->IsEmptyPK();
    });
    Require(enemy != units.end(), "wound policy fixture lacks a live AI unit");
    auto* actor = mode == 1 ? party : enemy->GetPtr();
    auto* owner = mode == 2 ? party->GetTBSPlayer() : (*enemy)->GetTBSPlayer();
    if (mode != 0)
        world->ChangeUnitPlayer(actor, owner);
    Require(actor->GetTBSPlayer() == owner && actor->IsAIUnit() == (mode != 2),
        "native world failed to assign the expected unit owner");

    auto* mission = actor->GetUnitRPG();
    auto* rpg = mission->GetRPGUnit();
    Require(!rpg->HasPerk(NRPG::N_PERK_LESS_INFLUENCE_OF_WOUNDS_FOR_TOHIT),
        "native wound fixture unexpectedly has the wound tolerance perk");
    rpg->Skills(NDb::ST_VP).SetConst(100);
    rpg->Skills(NDb::ST_VP).SetValue(40);
    rpg->Skills(NDb::ST_SHOOTING).SetConst(100);
    rpg->nHealedVP = 0;
    mission->ApplyCritical(NRPG::SCritical(NDb::CL_ANY, NDb::C_VP));
    const int shooting = rpg->Skills(NDb::ST_SHOOTING).GetCurrentMaxValue();
    std::printf("native wound owner case=%d ai=%d wounded skill=%d\n", mode, actor->IsAIUnit(), shooting);
    Require(shooting == (mode == 2 ? 75 : 60),
        "native wound penalties did not follow the current owner");
}

void ScriptedAckSpeaker(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    NWorld::CUnitServer* speaker = nullptr;
    for (const auto& unit : units) {
        if (!IsValid(unit))
            continue;
        const auto* rpgUnit = unit->GetUnitRPG()->GetRPGUnit();
        if (rpgUnit->GetRPGPersID() != rpgUnit->GetAckPersID()) {
            speaker = unit;
            break;
        }
    }
    Require(speaker, "native acknowledgement fixture lacks a speaker with a separate voice donor");
    const auto* rpgUnit = speaker->GetUnitRPG()->GetRPGUnit();
    auto* table = NDatabase::GetTable<NDb::CDBAck>();
    Require(table, "native acknowledgement fixture lacks its authored table");
    vector<NDb::CDBAck*> rows;
    CDBIterator<NDb::CDBAck> next(*table);
    while (rows.size() < 2 && next.MoveNext()) {
        auto* row = next.Get();
        if (IsValid(row) && IsValid(row->pCondition) && IsValid(row->pAckSequence))
            rows.push_back(row);
    }
    Require(rows.size() == 2, "native acknowledgement fixture needs separate speaker and donor rows");
    auto* own = rows[0];
    auto* donor = rows[1];
    const int condition = own->pCondition->GetRecordID();
    own->nRPGPersID = rpgUnit->GetRPGPersID();
    own->nConditionID = -1;
    donor->nRPGPersID = rpgUnit->GetAckPersID();
    donor->nConditionID = condition;
    donor->pCondition = own->pCondition;

    struct QueuedAck {
        CPtr<NWorld::CUnitServer> unit;
        CDBPtr<NDb::CDBAck> row;
        int operator&(CStructureSaver& fields) { fields.Add(2, &unit); fields.Add(3, &row); return 0; }
    };
    auto queueCounts = [&] {
        CStructureNetworkContext refs;
        auto fields = BorrowedObjectFields(world->GetGlobalAck(), &refs);
        list<QueuedAck> queued;
        CStructureSaver reader(fields, CStructureSaver::READ, &refs);
        reader.Add(3, &queued);
        std::pair<int, int> counts;
        for (const auto& ack : queued) {
            if (ack.unit.GetPtr() != speaker)
                continue;
            counts.first += ack.row.GetPtr() == own;
            counts.second += ack.row.GetPtr() == donor;
        }
        return counts;
    };
    world->GetGlobalAck()->AddAckSequence(speaker, donor);
    const auto before = queueCounts();
    Require(before.second >= 1, "serialized acknowledgement queue lost its control speaker or row");
    auto* script = world->GetOwnScript();
    Require(IsValid(script), "native acknowledgement fixture lacks its Lua state");
    NScript::luaPushCPtr(script->GetState(), speaker);
    script->SetGlobal("TestAckSpeaker");
    const string command = "UnitSayAck(TestAckSpeaker," + std::to_string(condition) + "); TestAckRan = 1";
    Require(script->DoString(command.c_str()) == 0, "UnitSayAck could not run through Lua");
    world->ExecuteOwnScript();
    const auto ran = script->GetGlobal("TestAckRan");
    Require(ran.IsNumber() && ran.GetNumber() == 1, "native Lua script did not reach the acknowledgement");
    script->Pop(1);
    const auto after = queueCounts();
    std::printf("scripted acknowledgement own=%d donor=%d\n", after.first - before.first, after.second - before.second);
    Require(after.first == before.first + 1 && after.second == before.second,
        "UnitSayAck skipped its speaker's linked condition or queued the voice donor's phrase");
}

void CrouchedClimbIdle(const char* databasePath, const char* resourcePath)
{
    LadderDescentFixture fixture(databasePath, resourcePath);
    auto& animation = fixture.actor->animator;
    animation.PlaceUnit(fixture.bottom);
    fixture.Ascend();
    auto* idleState = dynamic_cast<NAnimation::CSkeletonState*>(animation.GetSkeletonState());
    Require(idleState, "actor lacks a native skeleton idle state");
    auto flags = [&] { return idleState->state.nAnimFlagsPoseWeapon; };
    Require(!animation.CanActivateItem() && (flags() & NDb::CAnimation::POSE_STAND),
        "authored ladder approach did not retain its pre-climb standing idle flags");
    const auto transition = NAI::GetTransitionType(fixture.world->GetPathNetwork(),
        fixture.ledge.pos.p, fixture.approach.pos.p);
    const bool jump = transition == NAI::TT_JUMP || transition == NAI::TT_JUMP_BACK;
    Require(jump || transition == NAI::TT_MOVE || transition == NAI::TT_MOVE_DIAGONAL,
        "fixture lacks the native transition off the upper ledge");
    animation.Jump(fixture.ledge, fixture.approach, jump, transition == NAI::TT_JUMP_BACK);
    Require(animation.CanActivateItem(), "completing the climb did not release the inactive ledge pose");
    Require((flags() & NDb::CAnimation::POSE_CROUCH) && !(flags() & NDb::CAnimation::POSE_STAND),
        "completed crouched climb retained standing idle flags");
}

}

S2_TEST(UpstreamDamageFootballNoPush, Game()) { DamageConsequences(t.Database(), t.Resources(), 4); }
S2_TEST(UpstreamDamageFootballWeaponPush, Game()) { DamageConsequences(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamDamageKillMedal, Game()) { DamageConsequences(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamDamageMountedCleanup, Game()) { DamageConsequences(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamDamagePartyCamera, Game()) { DamageConsequences(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamRecordActionCosts, Game()) { RecordActionCosts(t.Database(), t.Resources()); }
S2_TEST(UpstreamBurstPracticeAccounting, Game()) { CombatActionPractice(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamDiagonalMovePracticeAccounting, Game()) { CombatActionPractice(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamCriticalLifetime) { CriticalLifetime(); }
S2_TEST(UpstreamCriticalDeathBandages, Game()) { CriticalHealthAndSession(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamCriticalHitSession, Game()) { CriticalHealthAndSession(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamCriticalNonnegativeBandages, Game()) { CriticalHealthAndSession(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamCorpseDensityCrowded, Game()) { CorpseDensity(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamCorpseDensityProtected, Game()) { CorpseDensity(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamPathCommandApproximateGoal, Game()) { PathCommandGoal(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamPathCommandExactGoal, Game()) { PathCommandGoal(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamDifficultySkillScaling) { DifficultySkillScaling(); }
S2_TEST(UpstreamPersonaSkillInitialization, Database()) { PersonaSkillInitialization(t.Database()); }
S2_TEST(UpstreamTakePerkDuringTreatment, Game()) { TakePerkDuringTreatment(t.Database(), t.Resources()); }
S2_TEST(UpstreamPKAdaptationPurchase, Game()) { TakePKAdaptation(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamPKAdaptationScript, Game()) { TakePKAdaptation(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamSelectedCriticalTreatmentLog, Database()) { SelectedCriticalTreatmentLog(t.Database()); }
S2_TEST(UpstreamPanzerkleinRegenerationBleeding, Database()) { PanzerkleinRegenerationBleeding(t.Database()); }
S2_TEST(UpstreamLookActionPointCost, Game()) { LookActionPointCost(t.Database(), t.Resources()); }
S2_TEST(UpstreamForcedActionOrphanedLatch, Game()) { ForcedActionReplacement(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamForcedActionReplacement, Game()) { ForcedActionReplacement(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamFallDamageMinimum, Game()) { FallDamageMinimum(t.Database(), t.Resources()); }
S2_TEST(UpstreamRealTimeTurnReset, Game()) { RealTimeTurnReset(t.Database(), t.Resources()); }
S2_TEST(UpstreamWishPoseStrafe, Game()) { WishPoseStrafe(t.Database(), t.Resources()); }
S2_TEST(UpstreamHideEmptyRosterSlot, Game()) { HideWithEmptyRosterSlot(t.Database(), t.Resources()); }
S2_TEST(UpstreamNormalStateCommandLifetime, Game()) { NormalStateCommandLifetime(t.Database(), t.Resources()); }
S2_TEST(UpstreamLadderDescentItemActivation, Game()) { LadderDescentItemActivation(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamLadderEmptySlotDraw, Game()) { LadderDescentItemActivation(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamLadderInactiveUpperLanding, Game()) { LadderDescentItemActivation(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamLadderJumpItemActivation, Game()) { LadderDescentItemActivation(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamForcedFallPose, Game()) { ForcedFallPose(t.Database(), t.Resources()); }
S2_TEST(UpstreamExecutorRetirementBudget, Game()) { ExecutorRetirementBudget(t.Database(), t.Resources()); }
S2_TEST(UpstreamRebuiltGridSupport, Game()) { RebuiltGridSupport(t.Database(), t.Resources()); }
S2_TEST(UpstreamCrouchedClimbIdle, Game()) { CrouchedClimbIdle(t.Database(), t.Resources()); }
S2_TEST(UpstreamScriptedAckSpeaker, Game()) { ScriptedAckSpeaker(t.Database(), t.Resources()); }
S2_TEST(UpstreamOwnerWoundPolicyAI, Game()) { OwnerWoundPolicy(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamOwnerWoundPolicyParty, Game()) { OwnerWoundPolicy(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamOwnerWoundPolicySpawn, Game()) { OwnerWoundPolicy(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamOrdinaryPlacementLockedAnchor, Game()) { OrdinaryPlacementAnchor(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamOrdinaryPlacementOpenAnchor, Game()) { OrdinaryPlacementAnchor(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamManualFirstTurnInterrupt, Game()) { ManualFirstTurnInterrupt(t.Database(), t.Resources()); }
S2_TEST(UpstreamVisibilityAudibleSweep, Game()) { DirectionalUnitVisibility(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamVisibilityHiddenNeutral, Game()) { DirectionalUnitVisibility(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamVisibilityTargetAlly, Game()) { DirectionalUnitVisibility(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamVisibilityWatcherAlly, Game()) { DirectionalUnitVisibility(t.Database(), t.Resources(), 0); }
}
