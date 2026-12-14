#include "TestSupport.h"
#include "../../Main/wMain.h"
#include "../../Main/MapBuild.h"
#include "../../Main/wUnitServer.h"
#include "../../Main/wUnitCommands.h"
#include "../../Main/wUnitExec.h"
#include "../../Main/wUnitStates.h"
#include "../../Main/AILog.h"
#include "../../Main/wOSBase.h"
#include "../../Main/RPGUnit.h"
#include "../../Main/RPGUnitMission.h"
#include "../../Main/RPGCritical.h"
#include "../../Main/RPGItem.h"
#include "../../Main/RPGItemSet.h"
#include "../../Main/wUnitAttackExec.h"
#include "../../Main/wUnitAttack.h"
#include "../../Main/rpgGlobal.h"
#include "../../Main/aiActions.h"
#include "../../Main/aiCommander.h"
#include "../../Main/aiCombatLogic.h"
#include "../../Main/aiJob.h"
#include "../../Main/aiMisc.h"
#include "../../Main/aiUnit.h"
#include "../../Main/aiInventory.h"
#include "../../Main/aiUnitState.h"
#include "../../Main/aiWeapon.h"
#include "../../Main/aiActionPlaceSource.h"
#include "../../Main/aiEvent.h"
#include "../../Main/aiFearReaction.h"
#include "../../Main/aiGrid.h"
#include "../../Main/aiCollider.h"
#include "../../Main/aiLocker.h"
#include "../../Main/aiMap.h"
#include "../../Main/aiReaction.h"
#include "../../Main/aiReactions.h"
#include "../../Main/aiRouteLogic.h"
#include "../../Main/aiRoute.h"
#include "../../Main/aiRouteMisc.h"
#include "../../Main/wMainPath.h"
#include "../../Main/aiMoveAction.h"
#include "../../Main/aiPath.h"
#include "../../DBFormat/DataDifficulty.h"
#include "../../Main/aistate.h"
#include "../../Main/aiTaskCommand.h"
#include "../../Main/aiThreatTracker.h"
#include "../../Main/eventUnit.h"
#include "../../Main/A5Script.h"
#include "../../Main/scriptPtr.h"
#include "../../Misc/RandomGen.h"
#include "../AIUnitFixture.h"
#include "../../DBFormat/DataRPG.h"
#include "../../DBFormat/DataMap.h"
#include "../../DBFormat/DataFormat.h"
#include "NativeCannonFixture.h"
#include <cstring>
#include <stdexcept>

namespace UpstreamTests
{
namespace
{
void DefaultDeploymentRoute(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    auto actor = std::find_if(units.begin(), units.end(), [](const auto& candidate) {
        return IsValid(candidate) && candidate->CanFight() && candidate->GetPosition().GetPose() == NAI::WALK &&
            candidate->IsAIUnit() && IsValid(NAI::GetAIUnit(candidate));
    });
    Require(actor != units.end(), "default deployment fixture lacks a standing native AI unit");
    auto* server = actor->GetPtr();
    auto* ai = NAI::GetAIUnit(server);
    ai->SetRouteLogic(nullptr);
    auto position = server->GetPosition();
    if (mode == 1) {
        position.pos.p.SetPose(NAI::CM_LAY);
        server->SetPosition(position);
    }
    SMapUnit authored;
    authored.eLogic = mode == 2 ? NDb::UL_ROAMING : NDb::UL_DEFAULT;
    authored.nRoamingRadius = 8;
    NAI::CreateUnitRoute(server, &authored);
    auto* route = dynamic_cast<NAI::CAIRouteLogic*>(ai->GetRouteLogic());
    if (mode == 1) {
        Require(!route && server->GetPosition() == position, "routeless prone unit acquired an order to stand up");
        return;
    }
    Require(route && route->IsCircled(), "ordinary deployment failed to install a native cyclical route");
    vector<CObj<NAI::CTaskCommand>> steps;
    CStructureNetworkContext routeRefs;
    auto fields = BorrowedObjectFields(route, &routeRefs);
    { CStructureSaver reader(fields, CStructureSaver::READ, &routeRefs); reader.Add(4, &steps); }
    if (mode == 2) {
        Require(std::any_of(steps.begin(), steps.end(), [](const auto& step) {
            auto* roam = dynamic_cast<NAI::CTaskCommandRoaming*>(step.GetPtr());
            return roam && roam->GetAPRadius() == 8;
        }), "default route generation replaced the authored roaming radius");
        return;
    }
    Require(steps.size() == 3 && dynamic_cast<NAI::CTaskCommandChangePose*>(steps[0].GetPtr()) &&
        dynamic_cast<NAI::CTaskCommandGoto*>(steps[1].GetPtr()) && dynamic_cast<NAI::CTaskCommandWait*>(steps[2].GetPtr()),
        "native default deployment route lost its stand, return and wait order");
    CStructureNetworkContext stepRefs;
    auto gotoFields = BorrowedObjectFields(steps[1], &stepRefs);
    NAI::SPosition anchor;
    { CStructureSaver reader(gotoFields, CStructureSaver::READ, &stepRefs); reader.Add(3, &anchor); }
    auto waitFields = BorrowedObjectFields(steps[2], &stepRefs);
    STime wait = 0;
    { CStructureSaver reader(waitFields, CStructureSaver::READ, &stepRefs); reader.Add(3, &wait); }
    Require(anchor.p == position.pos.p && wait == 100,
        "native default deployment route changed its anchor or authored wait time");
}

class SnipeRefreshReaction : public NAI::CAIReaction
{
    OBJECT_NOCOPY_METHODS(SnipeRefreshReaction);
    bool replaceLogic = false;
public:
    int updates = 0;
    SnipeRefreshReaction() = default;
    SnipeRefreshReaction(NAI::IAIUnit* unit, bool replace) : NAI::CAIReaction(unit), replaceLogic(replace) {}
    void Update() override {
        ++updates;
        if (replaceLogic)
            SetLogic(nullptr);
    }
};

void AISnipeCommandAP(const char* databasePath, const char* resourcePath, int mode)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    auto sniper = std::find_if(units.begin(), units.end(), [](const auto& unit) {
        return IsValid(unit) && unit->IsAIUnit() && unit->CanFight() && IsValid(NAI::GetAIUnit(unit));
    });
    Require(sniper != units.end(), "native snipe command fixture lacks an AI unit");
    auto* actor = sniper->GetPtr();
    auto* ai = NAI::GetAIUnit(actor);
    auto target = std::find_if(units.begin(), units.end(), [actor](const auto& unit) {
        return IsValid(unit) && unit.GetPtr() != actor && unit->CanFight();
    });
    Require(target != units.end(), "native snipe command fixture lacks a live target");
    world->GivePlayerTurn(actor->GetTBSPlayer());
    auto* mission = actor->GetUnitRPG();
    mission->StartNewTurn(actor->GetPosition().GetCP());
    mission->GetRPGUnit()->Skills(NDb::ST_SNIPE).SetConst(20);
    const int ap = actor->GetAP();
    Require(ap > 3, "native sniper must have more AP than the requested amount");
    const bool refresh = mode >= 2;
    CObj<SnipeRefreshReaction> reaction;
    if (refresh) {
        reaction = new SnipeRefreshReaction(ai, mode == 3);
        ai->SetReaction(reaction);
    }
    CObj<NWorld::CUnitStateSniping> aim = new NWorld::CUnitStateSniping(actor, target->GetPtr(), 20, NAI::HL_ANY);
    actor->SetState(aim);
    if (refresh) {
        actor->CollectSnipeAP(3);
        Require(!actor->HasCommand() && !actor->IsPerformingAction() && mission->GetSavedAP().nAP == 3,
            "native reaction refresh did not start from idle aim with stored AP");
        auto* commander = NAI::GetAICommander(actor);
        Require(IsValid(commander), "native reaction refresh has no real AI commander");
        for (int tick = 0; tick < 18 && reaction->updates == 0; ++tick)
            commander->Segment();
        Require(reaction->updates == 1, "native commander did not dispatch the pending reaction refresh");
        if (mode == 2)
            Require(actor->GetSnipingState() == aim.GetPtr() && mission->GetSavedAP().nAP == 3,
                "AI reaction refresh cancelled an idle sniper and discarded banked AP");
        else
            Require(!actor->IsSniping() && mission->GetSavedAP().nAP == 0,
                "replacing the AI's logic failed to cancel idle aim and clear its AP");
        return;
    }

    const bool legacy = mode == 1;
    const int spend = legacy ? 1 : 3;
    CObj<NWorld::CCmdCollectSnipeAP> restored = new NWorld::CCmdCollectSnipeAP;
    CStructureNetworkContext references;
    if (legacy) {
        CMemoryStream fields;
        auto mode = NWorld::CSAP_1AP;
        { CStructureSaver writer(fields, CStructureSaver::WRITE); writer.Add(2, &mode); }
        fields.Seek(0);
        { CStructureSaver reader(fields, CStructureSaver::READ); restored->operator&(reader); }
    } else {
        CObj<NAI::CAILogCollectSnipeAP> record = new NAI::CAILogCollectSnipeAP(ai, spend);
        list<CPtr<NWorld::CCommand>> commands;
        record->GetCommands(&commands);
        Require(commands.size() == 1, "native snipe plan did not emit one AP command");
        auto* order = dynamic_cast<NWorld::CCmdSetCommand*>(commands.front().GetPtr());
        Require(order && order->pUnit.GetPtr() == actor, "native snipe plan dropped the sniper identity");
        auto fields = BorrowedObjectFields(order->GetCmd(), &references);
        CStructureSaver reader(fields, CStructureSaver::READ, &references);
        restored->operator&(reader);
    }

    NWorld::EUnitCommandResult result = NWorld::UCR_UNAVAILABLE;
    CObj<NWorld::CCommandExecute> action = actor->CreateExecutor(restored, &result);
    Require(action && result == NWorld::UCR_OK, "restored snipe AP command was rejected");
    Require(action->GetStartAP() == spend, "native AI snipe command banked every remaining AP instead of the requested amount");
    auto fields = BorrowedObjectFields(action, &references);
    CObj<NWorld::CExecCollectSnipeAP> savedAction = new NWorld::CExecCollectSnipeAP;
    { CStructureSaver reader(fields, CStructureSaver::READ, &references); static_cast<CObjectBase*>(savedAction.GetPtr())->operator&(reader); }
    Require(savedAction->GetStartAP() == spend, "restored native snipe executor lost the AP amount");
    savedAction->Run();
    Require(aim->GetCollectedSnipeAP() == spend && mission->GetSavedAP().nAP == spend && actor->GetAP() == ap - spend,
        "native snipe executor did not transfer precisely the requested AP to its aim pool");
}

void CancelMountedGunner(const char* databasePath, const char* resourcePath)
{
    auto fixture = MakeNativeCannonFixture(databasePath, resourcePath);
    auto* world = fixture.world.GetPtr();
    auto* actor = fixture.actor.GetPtr();
    auto* cannon = fixture.cannon.GetPtr();
    auto* player = dynamic_cast<NWorld::CPlayer*>(actor->GetPlayer());
    Require(IsValid(player) && IsValid(player->GetCommander()), "native gunner has no player commander");
    world->GivePlayerTurn(player);
    auto* commander = player->GetCommander();
    commander->ClearList();
    CObj<NAI::IAIUnit> gunner = NAI::CreateAIUnit(actor, true);
    gunner->CancelCommand();
    Require(!commander->HasCommands(), "cancelling an unmounted unit queued a dismount");

    CObj<NWorld::CCmdCannon> mount = new NWorld::CCmdCannon(cannon);
    CObj<NWorld::CExecCannon> enter = new NWorld::CExecCannon(actor, cannon, true, mount);
    Require(enter->CanDoIt(actor->GetPosition()) == NWorld::UCR_OK, "native gunner cannot enter the authored cannon");
    enter->Run();
    world->GetTime()->Set(actor->animator.GetTimeEnd());
    enter->AnimationFinished();
    enter = nullptr;
    Require(actor->GetState() == NWorld::CUnit::ST_MACHINE_GUN && cannon->GetCurrentUnit() == actor,
        "native gunner did not mount the cannon");

    const int ap = actor->GetAP();
    gunner->CancelCommand();
    Require(commander->HasCommands(), "cancelling a mounted AI unit left no queued dismount");
    CObj<NWorld::CCommand> leave = commander->GetCommand();
    Require(commander->HasCommands(), "queued native dismount lost its continuation");
    CObj<NWorld::CCommand> resume = commander->GetCommand();
    auto* leaveOrder = dynamic_cast<NWorld::CCmdSetCommand*>(leave.GetPtr());
    auto* resumeOrder = dynamic_cast<NWorld::CCmdSetCommand*>(resume.GetPtr());
    auto* exit = leaveOrder ? dynamic_cast<NWorld::CCmdExitCannon*>(leaveOrder->GetCmd()) : nullptr;
    Require(exit && leaveOrder->pUnit.GetPtr() == actor && resumeOrder && resumeOrder->pUnit.GetPtr() == actor &&
        dynamic_cast<NWorld::CCmdContinue*>(resumeOrder->GetCmd()) && !commander->HasCommands(),
        "native mounted cancellation did not queue exit then continue for the gunner");
    Require(actor->GetAP() == ap && actor->GetState() == NWorld::CUnit::ST_MACHINE_GUN,
        "AI cancellation spent AP or detached the cannon before executing its order");
    NWorld::EUnitCommandResult result = NWorld::UCR_UNAVAILABLE;
    CObj<NWorld::CCommandExecute> dismount = actor->CreateExecutor(exit, &result);
    Require(dismount && result == NWorld::UCR_OK, "native mounted state rejected the queued exit command");
    dismount->Run();
    world->GetTime()->Set(actor->animator.GetTimeEnd());
    dismount->AnimationFinished();
    Require(!cannon->IsOccupied() && actor->GetState() != NWorld::CUnit::ST_MACHINE_GUN,
        "executing the queued native exit left the actor mounted");
}

void ScriptedFearReaction(const char* databasePath, const char* resourcePath, bool panic)
{
    auto world = FixtureWorld(databasePath, resourcePath);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    NAI::IAIUnit* brain = nullptr;
    for (const auto& unit : units) {
        if (!IsValid(unit) || !unit->IsAIUnit() || !unit->CanFight())
            continue;
        brain = NAI::GetAIUnit(unit);
        if (IsValid(brain))
            break;
    }
    Require(IsValid(brain), "scripted reaction fixture lacks a deployed AI unit");
    auto* script = world->GetOwnScript();
    Require(IsValid(script), "scripted reaction fixture lacks its mission Lua state");
    NScript::luaPushCPtr(script->GetState(), brain->GetUnitServer());
    script->SetGlobal("TestFearUnit");
    Require(script->DoString(panic ? "UnitSetPanicLogic(TestFearUnit)" : "UnitSetFearLogic(TestFearUnit)") == 0,
        "native Lua reaction command could not be queued");
    world->ExecuteOwnScript();

    auto* reaction = dynamic_cast<NAI::CAIFearReaction*>(brain->GetReaction());
    Require(IsValid(reaction), "native Lua command failed to install a fear reaction");
    CStructureNetworkContext refs;
    auto fields = BorrowedObjectFields(reaction, &refs);
    CStructureSaver reader(fields, CStructureSaver::READ, &refs);
    bool seeksCover = false;
    bool roams = true;
    int radius = -1;
    reader.Add(3, &seeksCover);
    reader.Add(4, &roams);
    reader.Add(5, &radius);
    Require(seeksCover == !panic && !roams && radius == 0,
        "native Lua panic and fear commands did not select their original cover and roaming policies");
}

class SchedulerProbe : public NAI::CAIJob
{
    OBJECT_NOCOPY_METHODS(SchedulerProbe);
public:
    bool idle = false;
    bool highest = false;
    int runs = 0;
    int completions = 0;

    void DoJob() override { ++runs; Finish(); }
    bool IsIdleJob() override { return idle; }
    bool IsHighestPriority() override { return highest; }
    void OnJobFinished() override { ++completions; }
};

void AIJobScheduler(int mode)
{
    CObj<NAI::IAIJobManager> scheduler = NAI::CreateAIJobManager();
    CObj<SchedulerProbe> first = new SchedulerProbe;
    CObj<SchedulerProbe> second = new SchedulerProbe;
    if (mode == 0) {
        first->idle = true;
        scheduler->Add(first);
        first->Finish();
        scheduler->Segment();
        scheduler->Segment();
        Require(first->runs == 0 && first->completions == 1,
            "job completed externally while idle was never retired or completed twice");
    } else if (mode == 1) {
        first->highest = true;
        second->highest = true;
        scheduler->Add(first);
        scheduler->Add(second);
        scheduler->RemoveDelayed(first);
        scheduler->RemoveDelayed(first);
        Require(scheduler->HasPassCalcerJobs(), "duplicate removal consumed another priority job's accounting");
        scheduler->Segment();
        Require(first->runs == 0 && first->completions == 0 && second->completions == 1 &&
            !scheduler->HasPassCalcerJobs(), "cancelled job ran or blocked the remaining priority job");
    } else if (mode == 2) {
        first->highest = true;
        scheduler->Add(first);
        scheduler->Add(second);
        scheduler->WaitForJob(second, first);
        first->Invalidate();
        for (int tick = 0; tick < 3; ++tick)
            scheduler->Segment();
        Require(first->runs == 0 && first->completions == 0 && second->completions == 1 &&
            !scheduler->HasPassCalcerJobs(), "invalidated priority job stranded its dependent");
    } else {
        for (int tick = 0; tick < 6; ++tick) {
            first->ReArm();
            scheduler->Add(first);
            scheduler->Segment();
        }
        Require(first->completions == 6, "short native scheduler ticks did not retire each job");
        CStructureNetworkContext refs;
        auto fields = BorrowedObjectFields(scheduler, &refs);
        float debt = 0.f;
        { CStructureSaver reader(fields, CStructureSaver::READ, &refs); reader.Add(3, &debt); }
        Require(debt >= -0.010001f && debt <= 0.200001f, "scheduler accumulated unbounded time credit");
    }
}

void AIAlarmWithoutRoute(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    list<CPtr<NWorld::CUnitServer>> actors;
    world->GetAllUnits(&actors);
    NAI::IAIUnit* owner = nullptr;
    NAI::IAIUnit* contact = nullptr;
    NAI::SAIState* shared = nullptr;
    for (const auto& actor : actors) {
        if (!IsValid(actor) || !actor->CanFight() || !actor->IsAIUnit() || !actor->GetUnitRPG()->CanMove())
            continue;
        auto* commander = dynamic_cast<NAI::CAICommander*>(actor->GetPlayer()->GetCommander());
        owner = NAI::GetAIUnit(actor);
        if (owner && commander) {
            shared = commander->GetAIState();
            break;
        }
    }
    Require(owner && shared, "alarm fixture has no tactical AI commander");
    auto* server = owner->GetUnitServer();
    for (const auto& actor : actors)
        if (IsValid(actor) && actor->CanFight() && server->GetDiplomacyState(actor) == NDb::DS_ENEMY) {
            contact = NAI::GetAIUnit(actor);
            if (contact)
                break;
        }
    Require(contact, "alarm fixture has no hostile unit");
    shared->Synchronize();
    owner->SetAIState(shared);
    vector<CPtr<NAI::IAIUnit>> supporters;
    shared->GetUnits(&supporters, true, false);
    Require(supporters.size() > 1, "alarm decision requires another active supporter");
    auto* network = dynamic_cast<NAI::CPathNetwork*>(world->GetPathNetwork());
    Require(network && network->GetLayer(0), "alarm map has no base layer for the airborne supporter");
    const auto* group = network->GetLayer(0)->pGroup.GetPtr();
    const NAI::SPathPlace base(group->GetXSize() / 2, group->GetYSize() / 2, 0);
    const CVec3 overhead = network->GetCP(base) + CVec3(0.f, 0.f, 20.f);
    NAI::SPosition remote;
    Require(NAI::MakeFlyPos(overhead, network, &remote),
        "alarm fixture cannot place an airborne supporter beyond navigation");
    vector<NAI::SPathPlace> ground;
    network->GetNearPlaces(SSphere(remote.GetCP(), 2.f), &ground);
    Require(ground.empty(), "airborne supporter has a nearby navigation destination");
    for (const auto& supporter : supporters)
        if (supporter != owner) {
            auto* unit = supporter->GetUnitServer();
            auto pose = unit->GetPosition();
            pose.pos = remote;
            unit->SetPosition(pose);
        }
    CObj<NAI::IAILogic> unreachable = NAI::CreateAIAlarmLogic(owner, contact);
    Require(!unreachable, "alarm fixture unexpectedly found a route to its supporter");

    auto* threat = owner->GetAIUnitState();
    Require(threat, "alarm actor has no native contact state");
    *threat = NAI::SAIUnitState();
    threat->SetUnit(owner);
    threat->AddEnemy(contact);
    threat->pEnemy = contact;
    threat->bScared = true;
    CObj<NAI::CAIReaction> reaction = NAI::CreateAINormalReaction(owner);
    owner->SetReaction(reaction);
    unsigned seed = 1;
    for (; seed < 512; ++seed) {
        GlobalGameRandom().SeedForHarness(seed);
        if (GlobalGameRandom().Get(100) < 40)
            break;
    }
    Require(seed != 512, "alarm fixture could not select the native successful roll");
    GlobalGameRandom().SeedForHarness(seed);
    auto expected = GlobalGameRandom();
    expected.Get(100);
    reaction->Update();
    Require(owner->GetReaction() == reaction && !threat->pEnemy && !threat->enemies.data.IsContain(contact, false) &&
        GlobalGameRandom().Get() == expected.Get(),
        "successful alarm decision fell through to fear behavior after the route factory returned empty");
}

void AIWeaponSwitchOrder(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, false, &game);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    NWorld::CUnitServer* actor = nullptr;
    NAI::IAIUnit* brain = nullptr;
    for (const auto& unit : units) {
        if (!IsValid(unit) || !unit->IsAIUnit() || !unit->CanFight() || unit->IsWearingPK() || unit->IsEmptyPK())
            continue;
        auto* candidate = NAI::GetAIUnit(unit);
        if (candidate && candidate->GetAIInventory()) {
            actor = unit.GetPtr();
            brain = candidate;
            break;
        }
    }
    Require(actor && brain, "weapon switch fixture lacks a native AI actor");
    auto* mission = actor->GetUnitRPG();
    auto* inventory = mission->GetInventory();
    auto* record = NDatabase::GetTable<NDb::CRPGWeapon>()->GetRecord(26);
    auto* fists = dynamic_cast<NRPG::CMeleeWeaponItem*>(mission->GetRPGUnit()->pDefaultWeapon.GetPtr());
    Require(record && fists, "weapon switch fixture lacks its gun or the actor's innate melee item");
    CObj<NRPG::CWeaponItem> oldGun = new NRPG::CWeaponItem(record);
    CObj<NRPG::CWeaponItem> newGun = new NRPG::CWeaponItem(record);
    if (inventory->Get(NDb::SLOT_1))
        inventory->TakeOff(NDb::SLOT_1);
    if (mode != 2)
        Require(inventory->Equip(NDb::SLOT_1, oldGun), "weapon switch could not equip its initial gun");
    Require(inventory->Activate(NDb::SLOT_1), "weapon switch could not activate the first slot");
    if (mode != 1) {
        CTPoint<int> point;
        Require(inventory->FindPlace(newGun, &point) && inventory->Place(point, newGun),
            "weapon switch could not place the replacement in the backpack");
    }
    CObj<NDb::CRPGItem> fillerRecord;
    if (mode == 0) {
        fillerRecord = new NDb::CRPGItem;
        fillerRecord->sSize = CTPoint<int>(1, 1);
        for (;;) {
            CObj<NRPG::IInventoryItem> filler = NRPG::CreateDummyItem(fillerRecord);
            CTPoint<int> point;
            if (!inventory->FindPlace(filler, &point))
                break;
            Require(inventory->Place(point, filler), "weapon switch could not fill its backpack control");
        }
        CTPoint<int> point;
        Require(!inventory->FindPlace(oldGun, &point), "full backpack still had room for the original gun");
    }
    const bool draw = mode != 1;
    const bool stow = mode != 2;
    CObj<NAI::IAIInventoryItem> bare = NAI::CreateAIMeleeWeapon(fists);
    CObj<NAI::IAIInventoryItem> oldItem = NAI::CreateAIFireArmsWeapon(brain, oldGun);
    CObj<NAI::IAIInventoryItem> newItem = NAI::CreateAIFireArmsWeapon(brain, newGun);
    brain->GetAIInventory()->SetCurrentItem(stow ? oldItem : bare);
    CObj<NAI::CAILogChangeWeapon> change = new NAI::CAILogChangeWeapon(brain, draw ? newItem : bare);
    list<CPtr<NWorld::CCommand>> commands;
    change->GetCommands(&commands);
    auto next = commands.begin();
    auto get = [&]() {
        Require(next != commands.end(), "weapon switch lost a native command");
        auto* wrapper = dynamic_cast<NWorld::CCmdSetCommand*>((next++)->GetPtr());
        Require(wrapper && wrapper->pUnit == actor, "weapon switch changed the owning actor");
        return wrapper->GetCmd();
    };
    vector<CObj<NWorld::CCmd>> transfers;
    using namespace NWorld;
    if (draw) {
        auto* move = dynamic_cast<CCmdMoveInventoryItem*>(get());
        Require(move && move->GetSource().eType == SItem::BACKPACK && move->GetSource().pItem == newGun &&
            move->GetTarget().eType == SItem::SLOT && move->GetTarget().nSlot == NDb::SLOT_1,
            "weapon switch must draw the replacement from the backpack first");
        transfers.push_back(move);
    }
    if (stow) {
        auto* move = dynamic_cast<CCmdMoveInventoryItem*>(get());
        Require(move && move->GetSource().eType == (draw ? SItem::HAND : SItem::SLOT) &&
            move->GetTarget().eType == SItem::BACKPACK && move->GetTarget().pItem == oldGun,
            "weapon switch did not stow the displaced gun from its actual location");
        transfers.push_back(move);
        auto* cleanup = get();
        Require(pSSClasses->GetObjectTypeID(cleanup) == 0x23074b40,
            "weapon switch did not queue native hand cleanup after stowing");
        transfers.push_back(cleanup);
    }
    auto* activate = dynamic_cast<CCmdSetActiveItem*>(get());
    Require(activate && activate->nSlot == NDb::SLOT_1 && dynamic_cast<CCmdArrangeInventory*>(get()) &&
        next == commands.end(), "weapon switch did not finish with slot selection and backpack arrangement");

    world->GivePlayerTurn(actor->GetTBSPlayer());
    for (const auto& order : transfers) {
        EUnitCommandResult result = UCR_UNAVAILABLE;
        CObj<CCommandExecute> executor = actor->CreateExecutor(order, &result);
        Require(executor && result == UCR_OK, "queued weapon transfer failed native validation");
        executor->Run();
        for (int phase = 0; phase < 2 && executor->IsExecuting(); ++phase) {
            executor->TimeLabelReached();
            executor->AnimationFinished();
        }
        Require(executor->GetState() == CCommandExecute::FINISHED, "queued weapon transfer did not finish");
    }
    Require(inventory->Get(NDb::SLOT_1) == (draw ? newGun.GetPtr() : nullptr) &&
        !actor->GetHandItem().pItem, "weapon switch left the wrong active slot or retained a hand item");
    if (stow)
        Require(std::any_of(inventory->GetItems().begin(), inventory->GetItems().end(),
            [&](const auto& entry) { return entry.pItem == oldGun; }), "weapon switch lost the stowed gun");
    if (mode == 0) {
        inventory->Take(oldGun);
        actor->SetHandItem(SItem(actor, SItem::SLOT, NDb::SLOT_1, oldGun));
        EUnitCommandResult result = UCR_UNAVAILABLE;
        const int ap = actor->GetAP();
        CObj<CCommandExecute> drop = actor->CreateExecutor(transfers.back(), &result);
        Require(drop && result == UCR_OK, "hand cleanup cannot run with the displaced item still in hand");
        drop->Run();
        Require(drop->GetState() == CCommandExecute::FINISHED && !actor->GetHandItem().pItem &&
            inventory->Get(NDb::SLOT_1) == newGun && actor->GetAP() == ap,
            "hand cleanup failed to clear the displaced item without spending action points");
    }
}

void SelfHealingWithBandagedHealth(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    const auto candidate = std::find_if(units.begin(), units.end(), [](const auto& unit) {
        return IsValid(unit) && unit->IsAIUnit() && unit->CanFight() && !unit->IsEmptyPK() && !unit->IsWearingPK();
    });
    Require(candidate != units.end(), "the healing fixture has no live AI character");
    auto* actor = candidate->GetPtr();
    auto* mission = actor->GetUnitRPG();
    auto* rpg = mission->GetRPGUnit();
    auto* inventory = mission->GetInventory();
    auto* record = NDatabase::GetTable<NDb::CRPGFirstAid>()->GetRecord(1);
    Require(record && record->nAPToUse == 0 && record->nRequiedSkill == 0 && record->nRequiredPerkID == 0,
        "the healing fixture needs a usable first-aid kit");
    CObj<NRPG::IInventoryItem> previous = inventory->TakeOff(NDb::SLOT_1);
    CObj<NRPG::CFirstAidItem> kit = new NRPG::CFirstAidItem(record);
    Require(inventory->Equip(NDb::SLOT_1, kit) && inventory->Activate(NDb::SLOT_1) && !kit->IsEmpty(),
        "could not equip the first-aid kit");

    auto& health = rpg->Skills(NDb::ST_VP);
    health.SetValue(health.GetCurrentMaxValue() / 4);
    rpg->nHealedVP = 0;
    mission->ApplyCritical(NRPG::SCritical(NDb::CL_ANY, NDb::C_VP));
    mission->ApplyCritical(NRPG::SCritical(NDb::CL_HEAD, NDb::C_WEAPONSKILL_REDUCTION, -1, 2.f, 1));
    auto* ai = NAI::GetAIUnit(actor);
    Require(ai && ai->IsUnderAIControl(), "the wounded unit has no AI controller");
    ai->Synchronize(false);
    Require(!ai->GetAIUnitState()->pEnemy, "the AI is already responding to an enemy");
    const float threshold = ai->GetMaxHP() * 0.3f;
    Require(ai->GetHP() > 0 && ai->GetHP() <= threshold, "the raw health is outside the healing threshold");
    const NAI::SPlaceWithAP place(ai->GetUnitPosition(), ai->GetAP());
    CObj<NAI::CAIHealAction> action = new NAI::CAIHealAction(ai);
    NAI::CAIHealAction::SInfo before, after;
    action->GetInfoInner(place, &before);
    Require(before.bCanDo && IsValid(before.pFirstAid) && before.pFirstAid->GetItem() == kit,
        "the AI cannot use its equipped kit before bandaging");

    rpg->nHealedVP = ai->GetMaxHP() / 4;
    Require(mission->GetTotalVP() > threshold && ai->GetHP() <= threshold,
        "the bandaged and raw values must straddle the healing threshold");
    action->GetInfoInner(place, &after);
    Require(!after.bCanDo && after.pFirstAid == before.pFirstAid,
        "the AI still spends first aid when bandaged health exceeds its threshold");
}

class SequenceDeploymentWorld : public NWorld::CWorld
{
    OBJECT_NOCOPY_METHODS(SequenceDeploymentWorld);
public:
    SequenceDeploymentWorld() = default;
    explicit SequenceDeploymentWorld(NRPG::CGlobalGame* game) : CWorld(game)
    {
        auto* variant = NDb::GetTemplVariant(810);
        Require(variant && !variant->pUnits.empty() && variant->pUnits.front(), "map has no authored units");
        CObj<NRPG::CGlobalPlayer> campaign = new NRPG::CGlobalPlayer;
        game->players.push_back(campaign);
        const int side = variant->pUnits.front()->nPlayer;
        auto* player = new NWorld::CPlayer(L"Sequence side", game, campaign, side);
        RegisterPlayer(player);
        CObj<NAI::CSequenceCommander> commander = new NAI::CSequenceCommander(this);
        commander->SetPlayer(player);
        player->SetCommander(commander);
    }
};

void MapDeploymentReactions(const char* databasePath, const char* resourcePath, bool sequence)
{
    NWorld::CWorld* (*sequenceFactory)(NRPG::CGlobalGame*) = [](NRPG::CGlobalGame* game) -> NWorld::CWorld* {
        return new SequenceDeploymentWorld(game);
    };
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, false, &game, 810, sequence ? sequenceFactory : nullptr);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    size_t checked = 0;
    for (const auto& unit : units) {
        if (!unit || !unit->CanFight() || unit->IsEmptyPK() || unit->IsAIUnit() == sequence) continue;
        auto* brain = NAI::GetAIUnit(unit);
        Require(brain, "authored unit has no world-owned control object");
        Require(bool(brain->GetReaction()) == !sequence,
            sequence ? "map deployment installed an AI reaction on a sequence-controlled unit"
                     : "map deployment omitted the reaction of an AI-controlled unit");
        ++checked;
    }
    Require(checked != 0, "map has no eligible unit on the requested side");
}

class AICollectionCallbackException: public std::runtime_error
{
public:
    AICollectionCallbackException(): std::runtime_error("expected AI collection callback exception") {}
};

class ThreatOwnerFixture: public NAI::AIUnitFixture
{
    OBJECT_NOCOPY_METHODS(ThreatOwnerFixture);
public:
    NAI::SAIUnitState threat;
    NAI::SAIState* shared = nullptr;
    bool exposeThreat = true;
    int sharedReads = 0;
    NAI::SAIState* GetAIState() override { ++sharedReads; return shared; }
    NAI::SAIUnitState* GetAIUnitState() override { return exposeThreat ? &threat : nullptr; }
};

class AIOwnerEventProbe: public NAI::IAIEvent
{
    OBJECT_NOCOPY_METHODS(AIOwnerEventProbe);
public:
    int calls = 0;
    NAI::SAIUnitState* received = nullptr;
    void Modify(NAI::SAIUnitState* state) override { ++calls; received = state; }
};

struct InlineAITrackerFields
{
    CPtr<NAI::CAIEventTrackerImpl> impl;
    int operator&(CStructureSaver& saver) { saver.Add(2, &impl); return 0; }
};

static CPtr<NAI::CAIEventTrackerImpl> ReadNativeAITracker(NAI::IAIUnit* owner)
{
    CStructureNetworkContext references;
    auto saved = BorrowedObjectFields(owner, &references);
    InlineAITrackerFields tracker;
    { CStructureSaver reader(saved, CStructureSaver::READ, &references); reader.Add(2, &tracker); }
    Require(IsValid(tracker.impl), "native AI wrapper did not retain its inline event tracker");
    return tracker.impl;
}

static void AIEventOwnerBinding(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, false, &game);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    NWorld::CUnitServer* actor = nullptr;
    NAI::IAIUnit* owner = nullptr;
    for (const auto& unit: units) {
        auto* wrapper = NAI::GetAIUnit(unit);
        if (IsValid(unit) && unit->CanFight() && unit->IsAIUnit() && IsValid(wrapper)) {
            actor = unit.GetPtr(); owner = wrapper; break;
        }
    }
    Require(actor && owner && owner->GetAIUnitState(), "event-owner fixture has no native AI actor");
    CObj<NAI::CAIEventTrackerImpl> restored;
    CObj<NAI::CAIEventTracker> legacyAdapter;
    CPtr<NAI::CAIEventTrackerImpl> impl = ReadNativeAITracker(owner);
    CObj<ThreatOwnerFixture> boundOwner;
    if (mode == 0) {
        // The serialized owner must win over a fresh global lookup for the same
        // server, including retained callbacks across wrapper replacement.
        boundOwner = new ThreatOwnerFixture;
        boundOwner->server = actor;
        boundOwner->threat.SetUnit(boundOwner);
        owner = boundOwner.GetPtr();
    }

    if (mode != 1) {
        restored = new NAI::CAIEventTrackerImpl;
        CStructureNetworkContext references;
        references.externalReferences = true;
        references.ids[actor] = 1; references.refs[1] = actor;
        references.ids[owner] = 2; references.refs[2] = owner;
        references.ids[restored.GetPtr()] = 3; references.refs[3] = restored.GetPtr();
        references.nextID = 100; references.include = [](CObjectBase*) { return false; };
        CPtr<NWorld::CUnitServer> server = actor;
        CPtr<NAI::IAIUnit> ownerRef = owner;
        if (mode == 2) {
            legacyAdapter = new NAI::CAIEventTracker(actor);
            references.ids[legacyAdapter.GetPtr()] = 4; references.refs[4] = legacyAdapter.GetPtr();
        }
        CMemoryStream saved;
        { CStructureSaver writer(saved, CStructureSaver::WRITE, &references);
          writer.Add(2, &server);
          if (mode == 2) writer.Add(3, &legacyAdapter); else writer.Add(3, &ownerRef); }
        saved.Seek(0);
        { CStructureSaver reader(saved, CStructureSaver::READ, &references); restored->operator&(reader); }
        Require(restored->GetUnit() == actor, "restored AI event tracker lost its server reference");
        impl = restored.GetPtr();
        if (mode == 2) {
            InlineAITrackerFields tracker; tracker.impl = restored.GetPtr();
            CMemoryStream legacyUnit;
            { CStructureSaver writer(legacyUnit, CStructureSaver::WRITE, &references); writer.Add(2, &tracker); }
            legacyUnit.Seek(0);
            { CStructureSaver reader(legacyUnit, CStructureSaver::READ, &references);
              static_cast<CObjectBase*>(owner)->operator&(reader); }
            impl = ReadNativeAITracker(owner);
        }
    }
    if (mode == 1) {
        CStructureNetworkContext references;
        auto saved = BorrowedObjectFields(impl, &references);
        CPtr<NAI::IAIUnit> serializedOwner;
        { CStructureSaver reader(saved, CStructureSaver::READ, &references); reader.Add(3, &serializedOwner); }
        Require(serializedOwner.GetPtr() == owner,
            "fresh AI event tracker serialized its adapter instead of the owning AI unit identity");
    }
    const int ap = actor->GetRPG()->GetAP();
    CObj<AIOwnerEventProbe> event = new AIOwnerEventProbe;
    impl->ThrowAIEvent(event);
    Require(event->calls == 1 && event->received == owner->GetAIUnitState(),
        "restored owner-identity AI event tracker did not deliver to its bound unit threat state");
    impl->ThrowAIEvent(nullptr);
    Require(event->calls == 1 && actor->GetRPG()->GetAP() == ap,
        "AI event owner binding duplicated delivery or changed live action points");
    Require(event->received->enemies.nLock == 0 && event->received->possibleEnemies.nLock == 0
            && event->received->allies.nLock == 0, "AI owner dispatch retained contact locks after returning");
    if (mode == 0) {
        boundOwner->Invalidate();
        impl->ThrowAIEvent(event);
        Require(event->calls == 1, "invalid bound AI owner was silently replaced by a global lookup");
    }

}

class AICollectionEventProbe: public NAI::IAIEvent
{
    OBJECT_NOCOPY_METHODS(AICollectionEventProbe);
public:
    CPtr<NAI::CAIEventTracker> tracker;
    CObj<NAI::IAIEvent> nested;
    int expectedDepth = 1, calls = 0;
    bool throwAfterUpdate = false;
    void Modify(NAI::SAIUnitState* state) override {
        ++calls;
        Require(state->enemies.nLock == expectedDepth && state->possibleEnemies.nLock == expectedDepth
                && state->allies.nLock == expectedDepth,
            "AI event callback ran without holding all three contact collection locks");
        state->enemies.bModified = state->possibleEnemies.bModified = state->allies.bModified = true;
        state->Update();
        Require(state->enemies.bModified && state->possibleEnemies.bModified && state->allies.bModified,
            "AI event callback consumed contact dirty flags before notification completed");
        if (IsValid(nested)) tracker->Notify(nested);
        Require(state->enemies.nLock == expectedDepth && state->possibleEnemies.nLock == expectedDepth
                && state->allies.nLock == expectedDepth,
            "nested AI notification corrupted its caller's collection lock depth");
        if (throwAfterUpdate) throw AICollectionCallbackException();
    }
};

static void AIEventCollectionLocks(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, false, &game);
    vector<CPtr<NWorld::CUnit>> units;
    world->GetAllUnits(&units);
    NWorld::CUnitServer* actor = nullptr;
    NAI::SAIUnitState* state = nullptr;
    for (auto& entry: units) {
        auto* unit = dynamic_cast<NWorld::CUnitServer*>(entry.GetPtr());
        if (!unit || !unit->CanFight()) continue;
        auto* ai = NAI::GetAIUnit(unit);
        if (ai && ai->IsUnderAIControl() && ai->GetAIUnitState()) {
            actor = unit; state = ai->GetAIUnitState(); break;
        }
    }
    Require(actor && state, "event-lock fixture has no live AI threat state");
    CObj<NAI::CAIEventTracker> tracker = new NAI::CAIEventTracker(actor);
    CObj<AICollectionEventProbe> outer = new AICollectionEventProbe;
    CObj<AICollectionEventProbe> inner = new AICollectionEventProbe;
    outer->tracker = inner->tracker = tracker.GetPtr();
    inner->expectedDepth = 2;
    outer->nested = inner.GetPtr();
    tracker->Notify(outer);
    Require(outer->calls == 1 && inner->calls == 1, "nested AI notification was lost or duplicated");
    Require(state->enemies.nLock == 0 && state->possibleEnemies.nLock == 0 && state->allies.nLock == 0,
        "completed AI notification retained contact collection locks");
    state->Update();
    Require(!state->enemies.bModified && !state->possibleEnemies.bModified && !state->allies.bModified,
        "contact collection dirty flags were not consumed after leaving notification");
    outer->nested = nullptr;
    outer->throwAfterUpdate = true;
    bool caught = false;
    try { tracker->Notify(outer); } catch (const AICollectionCallbackException&) { caught = true; }
    Require(caught && state->enemies.nLock == 0 && state->possibleEnemies.nLock == 0 && state->allies.nLock == 0,
        "throwing AI callback leaked contact collection locks");
}

class AIImmediateEventProbe: public NAI::IAIEvent
{
    OBJECT_NOCOPY_METHODS(AIImmediateEventProbe);
public:
    CPtr<NAI::CAIEventTrackerImpl> tracker;
    CObj<NAI::IAIEvent> nested;
    int expectedDepth = 0, calls = 0;
    bool throwAfterDelivery = false;
    void Modify(NAI::SAIUnitState* state) override {
        ++calls;
        std::printf("world AI callback depth=%d expected=%d\n", state->enemies.nLock, expectedDepth);
        Require(state->enemies.nLock == expectedDepth && state->possibleEnemies.nLock == expectedDepth
                && state->allies.nLock == expectedDepth,
            "world AI event incorrectly acquired reaction-side contact collection locks");
        state->enemies.SetModified(); state->possibleEnemies.SetModified(); state->allies.SetModified();
        Require(state->enemies.bModified == (expectedDepth < 1)
                && state->possibleEnemies.bModified == (expectedDepth < 1)
                && state->allies.bModified == (expectedDepth < 1),
            "world AI event did not respect its inherited contact lock depth");
        if (IsValid(nested)) tracker->ThrowAIEvent(nested);
        Require(state->enemies.nLock == expectedDepth && state->possibleEnemies.nLock == expectedDepth
                && state->allies.nLock == expectedDepth, "nested world AI event changed caller lock depths");
        if (throwAfterDelivery) throw AICollectionCallbackException();
    }
};

static void AIContactEventDispatch(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    NWorld::CUnitServer *actor = nullptr, *enemy = nullptr, *ally = nullptr;
    NAI::IAIUnit* owner = nullptr;
    for (const auto& unit: units) {
        auto* ai = NAI::GetAIUnit(unit);
        if (IsValid(unit) && unit->CanFight() && unit->IsAIUnit() && IsValid(ai)) {
            actor = unit.GetPtr(); owner = ai; break;
        }
    }
    Require(actor && owner && owner->GetAIUnitState(), "contact event fixture has no native AI actor");
    for (const auto& unit: units) {
        if (!IsValid(unit) || unit.GetPtr() == actor || !unit->CanFight() || !IsValid(NAI::GetAIUnit(unit))) continue;
        if (actor->GetDiplomacyState(unit) == NDb::DS_ENEMY) enemy = unit.GetPtr();
        else ally = unit.GetPtr();
    }
    Require(enemy && ally, "contact event fixture needs native hostile and allied contacts");
    auto* state = owner->GetAIUnitState();
    CObj<NAI::CAIEventTrackerImpl> impl = ReadNativeAITracker(owner).GetPtr();
    CObj<NAI::CAIEventTracker> reactionTracker = new NAI::CAIEventTracker(actor);
    auto clear = [&]() {
        state->enemies.data.units.clear(); state->possibleEnemies.data.units.clear(); state->allies.data.units.clear();
        state->enemies.data.positions.clear(); state->possibleEnemies.data.positions.clear(); state->allies.data.positions.clear();
        state->enemies.bModified = state->possibleEnemies.bModified = state->allies.bModified = false;
        state->enemies.nLock = state->possibleEnemies.nLock = state->allies.nLock = 0;
        state->pEnemy = state->pPossibleEnemy = state->pAlly = nullptr;
        state->selfModified.data = state->selfModified.bModified = false;
    };
    const int ap = actor->GetRPG()->GetAP(), hp = actor->GetUnitRPG()->GetTotalVP();
    const auto position = actor->GetPosition();
    clear();
    if (mode == 0) {
        CObj<AIImmediateEventProbe> outer = new AIImmediateEventProbe, inner = new AIImmediateEventProbe;
        outer->tracker = inner->tracker = impl.GetPtr(); outer->nested = inner.GetPtr();
        impl->ThrowAIEvent(outer);
        Require(outer->calls == 1 && inner->calls == 1, "nested immediate event was lost or duplicated");
        state->Update();
        Require(!state->enemies.bModified && !state->possibleEnemies.bModified && !state->allies.bModified,
            "immediate event left dirty contact flags unconsumed after Update");
        clear(); outer->nested = nullptr; outer->throwAfterDelivery = true;
        bool caught = false;
        try { impl->ThrowAIEvent(outer); } catch (const AICollectionCallbackException&) { caught = true; }
        Require(caught && state->enemies.nLock == 0 && state->possibleEnemies.nLock == 0 && state->allies.nLock == 0,
            "throwing immediate event corrupted collection locks");
        clear(); outer->throwAfterDelivery = false; outer->expectedDepth = 2;
        state->enemies.nLock = state->possibleEnemies.nLock = state->allies.nLock = 2;
        impl->ThrowAIEvent(outer);
        Require(state->enemies.nLock == 2 && state->possibleEnemies.nLock == 2 && state->allies.nLock == 2,
            "immediate delivery erased inherited locks");
        state->enemies.nLock = state->possibleEnemies.nLock = state->allies.nLock = 0;
    } else if (mode == 1) {
        CObj<NAI::IAIEvent> confirmed = NAI::CreateAIEnemyEvent(NAI::GetAIUnit(enemy));
        CObj<NAI::IAIEvent> allied = NAI::CreateAIAllyNeedHelpEvent(NAI::GetAIUnit(ally));
        reactionTracker->Notify(confirmed); reactionTracker->Notify(allied);
        std::printf("reaction contact flags=%d,%d,%d\n", state->enemies.bModified,
            state->possibleEnemies.bModified, state->allies.bModified);
        Require(state->enemies.data.units.size() == 1 && state->allies.data.units.size() == 1,
            "reaction notification failed to edit actual native contact membership");
        Require(!state->enemies.bModified && !state->possibleEnemies.bModified && !state->allies.bModified,
            "reaction-side contact edits incorrectly armed new collection dirty flags");
        state->Update();
        Require(!IsValid(state->pEnemy) && !IsValid(state->pAlly) && !state->IsModified(),
            "reaction-side edits unexpectedly triggered threat selection or another reaction");
        state->enemies.bModified = state->possibleEnemies.bModified = state->allies.bModified = true;
        reactionTracker->Notify(confirmed);
        Require(state->enemies.bModified && state->possibleEnemies.bModified && state->allies.bModified,
            "reaction-side notification discarded pre-existing contact dirty flags");
        state->Update();
        Require(state->pEnemy.GetPtr() == NAI::GetAIUnit(enemy) && state->pAlly.GetPtr() == NAI::GetAIUnit(ally)
                && !state->enemies.bModified && !state->possibleEnemies.bModified && !state->allies.bModified,
            "pre-existing contact updates failed to derive native targets after notification");
    } else if (mode == 2) {
        // Use the actual globally registered world producer/consumer path, not a probe event.
        NGlobal::ThrowEvent(NWorld::CEventOnSeeNewEnemy(actor, enemy, world->IsRealTime()));
        Require(state->enemies.data.units.size() == 1 && state->enemies.bModified,
            "new world sighting failed to arm its actual contact update");
        state->Update();
        Require(state->pEnemy.GetPtr() == NAI::GetAIUnit(enemy) && state->IsModified() && !state->enemies.bModified,
            "world sighting failed to select the native hostile and arm its reaction");
        std::printf("global sighting: contact selected, reaction armed, locks=%d\n", state->enemies.nLock);
    } else {
        CObj<ThreatOwnerFixture> bound = new ThreatOwnerFixture;
        bound->server = actor; bound->threat.SetUnit(bound);
        CObj<NAI::CAIEventTrackerImpl> guarded = new NAI::CAIEventTrackerImpl(bound, actor);
        CObj<AIOwnerEventProbe> event = new AIOwnerEventProbe;
        guarded->ThrowAIEvent(event);
        Require(event->calls == 1 && event->received == &bound->threat, "valid bound state did not receive event");
        guarded->ThrowAIEvent(nullptr);
        bound->threat.SetUnit(nullptr); guarded->ThrowAIEvent(event);
        bound->threat.SetUnit(bound); bound->server = nullptr; guarded->ThrowAIEvent(event);
        bound->server = actor; bound->exposeThreat = false; guarded->ThrowAIEvent(event);
        bound->exposeThreat = true;
        CObj<AIOwnerEventProbe> invalid = new AIOwnerEventProbe; invalid->Invalidate();
        guarded->ThrowAIEvent(invalid);
        Require(event->calls == 1 && invalid->calls == 0, "invalid event or state owner passed immediate delivery guard");
        bound->Invalidate(); guarded->ThrowAIEvent(event);
        Require(event->calls == 1, "invalid bound owner was replaced during immediate event delivery");
    }
    Require(state->enemies.nLock == 0 && state->possibleEnemies.nLock == 0 && state->allies.nLock == 0,
        "contact delivery retained locks after returning");
    Require(actor->GetRPG()->GetAP() == ap && actor->GetUnitRPG()->GetTotalVP() == hp && actor->GetPosition() == position,
        "contact event delivery changed native AP, health or position");
}

void AIContactPerception(const char* databasePath, const char* resourcePath, bool bullet)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    auto* hostile = MovementPolicyActor(world);
    const auto receiver = std::find_if(units.begin(), units.end(), [&](const auto& unit) {
        return IsValid(unit) && unit->IsAIUnit() && unit->CanFight() && unit->GetPose() == NAI::WALK &&
            unit->GetDiplomacyState(hostile) == NDb::DS_ENEMY && IsValid(NAI::GetAIUnit(unit));
    });
    Require(receiver != units.end(), "perception fixture needs a standing native hostile observer");
    auto* actor = receiver->GetPtr();
    auto* state = NAI::GetAIUnit(actor)->GetAIUnitState();
    auto* enemy = NAI::GetAIUnit(hostile);
    Require(state && IsValid(enemy), "perception fixture has no native contact state");
    auto contains = [&](const auto& contacts) {
        return std::find(contacts.data.units.begin(), contacts.data.units.end(), enemy) != contacts.data.units.end();
    };
    if (!bullet) {
        Require(world->IsTurnBased(), "lost contact fixture did not begin in a turn-based battle");
        state->RemovePossibleEnemy(enemy);
        state->AddEnemy(enemy);
        NGlobal::ThrowEvent(NWorld::CEventOnLostEnemyFromSight(actor, hostile));
        Require(contains(state->enemies) && !contains(state->possibleEnemies), "turn-based loss bypassed next-turn contact refresh");
        world->StartSequence();
        Require(world->IsSequence() && !world->IsTurnBased(),
            "lost contact fixture did not enter the distinct scripted sequence state");
        state->RemovePossibleEnemy(enemy);
        state->AddEnemy(enemy);
        NGlobal::ThrowEvent(NWorld::CEventOnLostEnemyFromSight(actor, hostile));
        Require(!contains(state->enemies) && contains(state->possibleEnemies),
            "native lost contact stayed confirmed during a scripted sequence");
        return;
    }

    state->RemoveEnemy(enemy);
    state->RemovePossibleEnemy(enemy);
    auto* map = world->GetAIMap();
    CVec3 hitLocation;
    Require(map->GetUnitHLPos(&hitLocation, map->GetHull(actor), 0), "bullet perception fixture needs the actual location-zero hull");
    CRay shot;
    shot.ptDir = CVec3(1, 0, 0);
    shot.ptOrigin = hitLocation + CVec3(-1, 0, 3);
    NGlobal::ThrowEvent(NWorld::CEventOnBullet(hostile, actor, shot, 4.f));
    Require(!contains(state->possibleEnemies), "native bullet perception accepted a ray outside the complete contact corridor");
    shot.ptOrigin.z = hitLocation.z + 2.45f;
    Require(shot.ptOrigin.z - actor->GetPosition().GetCP().z > 2.5f,
        "bullet perception fixture did not distinguish the hull point from the ground position");
    NGlobal::ThrowEvent(NWorld::CEventOnBullet(hostile, actor, shot, 4.f));
    Require(contains(state->possibleEnemies), "native bullet perception measured from the feet instead of the hit location");
}

void AICommandLogPolicy(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    auto* ai = NAI::GetAIUnit(actor);
    Require(IsValid(ai), "AI log fixture needs a native unit wrapper");
    ai->Synchronize(false);
    if (mode == 0) {
        auto target = actor->GetPosition();
        target.bRun = true;
        target.pos.p.SetDirection((target.pos.p.GetDirection() + 2) & 7);
        CObj<NAI::CAILogPosition> move = new NAI::CAILogPosition(ai, target, NAI::CROUCH);
        CStructureNetworkContext refs;
        auto fields = BorrowedObjectFields(move, &refs);
        CObj<NAI::CAILogPosition> restored = new NAI::CAILogPosition;
        { CStructureSaver reader(fields, CStructureSaver::READ, &refs); static_cast<CObjectBase*>(restored.GetPtr())->operator&(reader); }
        Require(restored->pAIUnit == ai, "movement log fixture lost the restored native AI unit reference");
        restored->Commit();
        CStructureNetworkContext snapshotRefs;
        auto snapshotFields = BorrowedObjectFields(CastToObjectBase(ai), &snapshotRefs);
        NAI::SUnitPosition snapshot;
        { CStructureSaver reader(snapshotFields, CStructureSaver::READ, &snapshotRefs); reader.Add(4, &snapshot); }
        Require(snapshot == target, "restored AI movement log lost the full planning destination including run state");
        list<CPtr<NWorld::CCommand>> commands;
        restored->GetCommands(&commands);
        Require(commands.size() == 2, "normal native AI move should issue wish pose and path");
        const auto* order = dynamic_cast<NWorld::CCmdSetCommand*>(commands.back().GetPtr());
        const auto* path = order ? dynamic_cast<NWorld::CCmdPath*>(order->GetCmd()) : nullptr;
        Require(path && path->ptDst == target.pos && path->eParams == NAI::PF_USE_POSEDIR && path->bCanFindNotExact,
            "AI movement command lost its final direction or approximate path fallback");
    } else if (mode == 1) {
        auto* authored = NDb::GetWeapon(26);
        Require(IsValid(authored) && authored->shootModes[NDb::SM_Snap], "AI mode fixture needs an authored snap firearm");
        authored->shootModes[NDb::SM_Snipe] = false;
        CObj<NRPG::CWeaponItem> item = new NRPG::CWeaponItem(authored);
        CObj<NAI::CAIFireArmsWeapon> weapon = new NAI::CAIFireArmsWeapon(ai, item);
        for (auto mode : {NDb::SM_Snap, NDb::SM_Snipe}) {
            CObj<NAI::CAILogChangeShootMode> change = new NAI::CAILogChangeShootMode(ai, weapon, mode);
            list<CPtr<NWorld::CCommand>> commands;
            change->GetCommands(&commands);
            Require(commands.size() == (mode == NDb::SM_Snap ? 1 : 0), "AI emitted a fire-mode command unsupported by the planned item");
        }
    } else {
        CObj<NAI::CAILogRecord> base = new NAI::CAILogRecord(ai);
        for (bool legacy : {true, false}) {
            CStructureNetworkContext refs;
            refs.externalReferences = true;
            refs.include = [](CObjectBase*) { return false; };
            auto* unitObject = CastToObjectBase(ai);
            refs.ids[unitObject] = 101;
            refs.refs[101] = unitObject;
            CMemoryStream fields;
            int changedAP = 31, maxAP = 91, oldAP = 67;
            {
                CStructureSaver writer(fields, CStructureSaver::WRITE, &refs);
                writer.Add(2, base.GetPtr());
                if (legacy)
                    writer.Add(3, &oldAP);
                writer.Add(legacy ? 4 : 3, &changedAP);
                writer.Add(legacy ? 5 : 4, &maxAP);
            }
            fields.Seek(0);
            CObj<NAI::CAILogSpendAP> spend = new NAI::CAILogSpendAP;
            { CStructureSaver reader(fields, CStructureSaver::READ, &refs); static_cast<CObjectBase*>(spend.GetPtr())->operator&(reader); }
            Require(spend->pAIUnit == ai, "AI log fixture lost its native unit reference");
            spend->Commit();
            int actualAP, actualMax;
            ai->GetAP(&actualAP, &actualMax);
            Require(actualAP == changedAP && actualMax == maxAP,
                "AI spend log loaded the wrong AP fields from an original or legacy tagged record");
        }
    }
}

void AILogicReadiness(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    const auto active = std::find_if(units.begin(), units.end(), [&](const auto& unit) {
        return IsValid(unit) && IsValid(NAI::GetAIUnit(unit)) && unit->CanFight() && !unit->IsPerformingAction() && world->IsUnitActive(unit);
    });
    Require(active != units.end(), "AI logic fixture needs a ready native unit with battle control");
    auto* actor = active->GetPtr();
    auto* ai = NAI::GetAIUnit(actor);
    ai->Synchronize(false);
    CObj<NAI::CAILogic> logic = new NAI::CAILogic(ai);
    if (mode == 0) {
        Require(logic->IsActive(), "new native AI logic should start resumed");
        logic->Pause();
        logic->Pause();
        Require(!logic->IsActive() && !logic->CanGetCommand(), "nested AI pause did not block its commands");
        CStructureNetworkContext refs;
        auto fields = BorrowedObjectFields(logic, &refs);
        int depth = 0;
        { CStructureSaver reader(fields, CStructureSaver::READ, &refs); reader.Add(2, &depth); }
        Require(depth == -2, "native AI pause depth used the old sign in its saved record");
        logic->Resume();
        Require(!logic->IsActive(), "one resume released both nested pauses");
        logic->Resume();
        logic->Resume();
        Require(logic->IsActive(), "paired resumes did not restore command readiness");
    } else if (mode == 1) {
        Require(logic->CanGetCommand(), "active idle AI logic failed the command-readiness control");
        logic->Finish();
        Require(!logic->CanGetCommand(), "finished native AI logic still accepted commands");
        const auto inactive = std::find_if(units.begin(), units.end(), [&](const auto& unit) {
            return IsValid(unit) && IsValid(NAI::GetAIUnit(unit)) && unit->CanFight() && !unit->IsPerformingAction() && !world->IsUnitActive(unit);
        });
        Require(inactive != units.end(), "AI readiness fixture needs an idle unit belonging to the other side");
        CObj<NAI::CAILogic> waiting = new NAI::CAILogic(NAI::GetAIUnit(*inactive));
        Require(!waiting->CanGetCommand(), "AI logic accepted commands before its side gained control");
    } else {
        ai->ClearNonFreezeCounter();
        logic->DoCommand(nullptr);
        Require(!logic->HasCommands() && ai->GetNonFreezeCounter() == 25, "invalid AI command did not add the original 25 loop units");
        CStructureNetworkContext refs;
        auto fields = BorrowedObjectFields(CastToObjectBase(ai), &refs);
        int saved = 0;
        { CStructureSaver reader(fields, CStructureSaver::READ, &refs); reader.Add(13, &saved); }
        Require(saved == 25, "native AI serialized loop counter disagrees with the running counter units");
    }
}

void AIPanzerkleinPolicy(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    auto* ai = NAI::GetAIUnit(actor);
    Require(IsValid(ai), "AI Panzerklein fixture needs its native unit wrapper");
    NDb::CRPGPers* persona = nullptr;
    CDBIterator<NDb::CRPGPers> people(*NDatabase::GetTable<NDb::CRPGPers>());
    while (!persona && people.MoveNext()) {
        auto* candidate = people.Get();
        auto* suit = candidate->pPanzerklein.GetPtr();
        if (IsValid(suit) && !suit->bHasNoHead && suit->nMaxVP > 0 && IsValid(candidate->pModel))
            persona = candidate;
    }
    Require(IsValid(persona), "AI Panzerklein fixture needs an authored empty shell");
    auto* network = world->GetPathNetwork();
    const auto origin = actor->GetPosition().GetCP();
    vector<NAI::SPathPlace> candidates;
    network->GetNearPlaces(SSphere(origin, 12.f), &candidates);
    auto spawn = std::find_if(candidates.begin(), candidates.end(), [&](auto& point) {
        point.SetPose(NAI::CM_STAND);
        const auto delta = NAI::SPosition(point, network).GetCP() - origin;
        return fabs(delta.z) < 0.1f && fabs(delta) > 2.f && fabs(delta) < 7.f && network->IsPassable(point) &&
            !network->IsLocked(point) && NAI::IsBigLockerPlacePassable(network, point);
    });
    Require(spawn != candidates.end(), "AI Panzerklein fixture has no free heavy footprint near the pilot");
    CObj<NWorld::CUnitServer> shell = world->AddUnitInGame(*spawn, NRPG::CreateUnit(persona), nullptr);
    Require(IsValid(shell) && shell->IsEmptyPK(), "AI Panzerklein fixture failed to deploy its empty shell");
    shell->Update();
    MarkNewDGFrame();
    world->GetAIMap()->Sync();

    if (mode == 3) {
        auto* map = world->GetAIMap();
        int hulls = 0;
        for (auto next : candidates) {
            next.SetPose(NAI::CM_STAND);
            if (!next.IsIntegral() || next.IsFinal() || !network->IsPassable(next) || network->IsLocked(next) ||
                !NAI::IsBigLockerPlacePassable(network, next))
                continue;
            auto position = shell->GetPosition();
            position.pos.p = next;
            network->Unlock(shell);
            shell->SetPosition(position);
            shell->animator.AlignTime();
            shell->animator.PlaceUnit(position);
            shell->Update();
            MarkNewDGFrame();
            map->Sync();
            CVec3 target;
            if (!map->GetUnitHLPos(&target, map->GetHull(shell), NAI::HL_ANY))
                continue;
            ++hulls;
            SBound bound;
            bound.SphereInit(target, 2.5f);
            NAI::CCollider collider;
            map->PrepareCollider(&collider, bound, 0.5f, NWorld::TS_PASS_BLOCKER);
            if (collider.DoesIntersect(target, 0.31f))
                continue;
            vector<NAI::SPathPlace> originalNeighborhood;
            network->GetNearPlaces(SSphere(target - CVec3(0, 0, 0.5f), 1.5f), &originalNeighborhood);
            vector<NAI::SPathPlace> centeredNeighborhood;
            network->GetNearPlaces(SSphere(target, 1.5f), &centeredNeighborhood);
            bool hasBlockedApproach = false;
            for (auto approach : originalNeighborhood) {
                approach.SetPose(NAI::CM_STAND);
                if (network->GetPassability(approach) == NAI::AIP_NOT_PASSABLE)
                    continue;
                const SSphere sweep(NAI::SPosition(approach, network).GetCP() + CVec3(0, 0, 0.5f), 0.31f);
                if (collider.CollideBool(sweep, target - sweep.ptCenter, &NCollider::skipAnalyzer)) {
                    hasBlockedApproach = true;
                    break;
                }
            }
            if (!hasBlockedApproach && (originalNeighborhood == centeredNeighborhood || centeredNeighborhood.empty()))
                continue;
            vector<NAI::SPathPlace> approaches;
            NWorld::GetCorpsePickupPlaces(shell, &approaches);
            Require(!approaches.empty(), "empty suit pickup has no usable candidate beside authored geometry");
            for (auto approach : approaches) {
                Require(std::any_of(centeredNeighborhood.begin(), centeredNeighborhood.end(), [&](const auto& point) {
                    return NAI::IsSamePlace(approach, point, 0x1feffff);
                }), "empty suit pickup included a tile outside its hull-centered approach radius");
                const SSphere sweep(NAI::SPosition(approach, network).GetCP() + CVec3(0, 0, 0.5f), 0.31f);
                Require(!collider.CollideBool(sweep, target - sweep.ptCenter, &NCollider::skipAnalyzer),
                    "empty suit pickup offered a standing approach through a native movement blocker");
            }
            Require(hasBlockedApproach || approaches.size() == centeredNeighborhood.size(),
                "empty suit pickup lost a tile in the hull-centered approach radius");
            return;
        }
        std::printf("empty suit hull observations=%d\n", hulls);
        Require(false, "suit approach fixture found no authored blocker crossed by an old candidate");
        return;
    }

    if (mode == 1) {
        world->GivePlayerTurn(actor->GetTBSPlayer());
        actor->GetUnitRPG()->StartNewTurn(origin);
        auto& melee = shell->GetUnitRPG()->GetRPGUnit()->Skills(NDb::ST_MELEE);
        melee.SetConst(20);
        CObj<NWorld::CCmdTakeCorpse> command = new NWorld::CCmdTakeCorpse(shell);
        Require(shell->IsAddedToVisitor() && int(melee) == 20 && shell->GetUnitRPG()->GetTotalVP() > 0,
            "eligible shell fixture lacks a visible healthy hull and positive effective skill");
        vector<NAI::SPathPlace> approaches;
        network->GetNearPlaces(SSphere(shell->GetPosition().GetCP(), 2.f), &approaches);
        const auto previous = actor->GetPosition();
        bool reachable = false;
        vector<NAI::SPathPlace> pickup;
        NWorld::GetCorpsePickupPlaces(shell, &pickup);
        std::printf("empty suit native hull=%d, pickup places=%zu at (%.2f, %.2f, %.2f)\n",
            IsValid(world->GetAIMap()->GetHull(shell)), pickup.size(), shell->GetPosition().GetCP().x,
            shell->GetPosition().GetCP().y, shell->GetPosition().GetCP().z);
        actor->SetWishPose(NAI::RUN);
        for (auto place : approaches) {
            place.SetPose(NAI::CM_STAND);
            if (!network->IsPassable(place) || network->IsLocked(place))
                continue;
            network->Unlock(actor);
            auto position = previous;
            position.pos.p = place;
            actor->SetPosition(position);
            if (actor->CanDo(command) == NWorld::UCR_OK) {
                reachable = true;
                break;
            }
        }
        Require(reachable, "eligible shell fixture is unreachable through the ordinary take command");
        ai->Synchronize(false);
        CObj<NAI::CAIWearPKAction> mount = new NAI::CAIWearPKAction(ai);
        NAI::CAIWearPKAction::SInfo eligible;
        mount->GetInfoInner(NAI::SPlaceWithAP(actor->GetPosition(), 100), &eligible);
        Require(eligible.bCanDo && eligible.pPK == shell, "AI Panzerklein fixture cannot reach the eligible suit");
        melee.SetConst(0);
        NAI::CAIWearPKAction::SInfo invalid;
        mount->GetInfoInner(NAI::SPlaceWithAP(actor->GetPosition(), 100), &invalid);
        Require(!invalid.bCanDo && shell->GetUnitRPG()->GetTotalVP() > 0,
            "AI accepted a healthy empty shell with a zero effective melee skill");
        return;
    }

    CObj<NAI::CAIThrowGrenadeAction> throwGrenade = new NAI::CAIThrowGrenadeAction(ai);
    CObj<NAI::CAIShootAction> shoot = new NAI::CAIShootAction(ai);
    Require(throwGrenade->CanPerform() && shoot->CanPerform(), "ordinary pilot failed the native action availability control");
    Require(shell->WearAsPK(true), "AI Panzerklein fixture could not prepare the native shell");
    network->Unlock(actor);
    actor->SetPosition(shell->GetPosition());
    actor->FlipPanzerklein(shell, false, false);
    ai->Synchronize(false);
    Require(actor->IsWearingPK(), "AI Panzerklein fixture did not mount the real suit");
    if (mode == 0) {
        Require(shoot->CanPerform() && !throwGrenade->CanPerform(), "worn suit did not restrict AI grenade actions while retaining firing");
        return;
    }

    NAI::SAIState state;
    state.pWorld = world.GetPtr();
    state.pPlayer = actor->GetPlayer();
    state.enemyGroups.resize(1);
    state.enemyGroups.front().ptCenter = origin;
    ai->SetAIState(&state);
    struct RestoreAIState { NAI::IAIUnit* ai; ~RestoreAIState() { ai->SetAIState(nullptr); } } restore{ai};
    auto& health = shell->GetUnitRPG()->GetRPGUnit()->Skills(NDb::ST_VP);
    health.Modify(health.GetMaxValue() / 10 - int(health));
    auto* charge = NDb::GetRPGGrenade(1);
    Require(IsValid(charge), "AI suicide-suit fixture has no authored explosive charge");
    persona->pPanzerklein->pSelfExplosion = charge;
    CObj<NAI::CAITerrorPKAction> rush = new NAI::CAITerrorPKAction(ai);
    NAI::CAITerrorPKAction::SInfo withCharge;
    const NAI::SPlaceWithAP place(actor->GetPosition(), 100);
    rush->GetInfoInner(place, &withCharge);
    Require(withCharge.bCanDo, "low-health suit did not pass the suicide-charge control");
    persona->pPanzerklein->pSelfExplosion = nullptr;
    NAI::CAITerrorPKAction::SInfo noCharge;
    rush->GetInfoInner(place, &noCharge);
    Require(!noCharge.bCanDo, "AI started a suicide rush in an armored suit without a charge");
}

// Difficulty option AICheckCorpses: an AI approach must not stall because a fallen ally lies nearby.
// 0: the ally lies on the unit's own tile, so every safe search fails; the unit still gets a route.
// 1: the ally lies on the direct line; the bounded search keeps looking for an approach around it.
void AIRoundUpAroundCorpse(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game, 4517);
    auto* actor = MovementPolicyActor(world);
    auto* network = world->GetPathNetwork();
    const auto origin = actor->GetPosition();
    auto* difficulty = world->GetGlobalGame()->pDifficulty.GetPtr();
    Require(IsValid(difficulty), "the fixture has no difficulty record");
    struct RestoreOption { NDb::CDBDifficulty* record; bool value; ~RestoreOption() { record->bAICheckCorpses = value; } }
        restore{difficulty, difficulty->bAICheckCorpses};
    difficulty->bAICheckCorpses = true;

    // The approach target is a reachable place at medium range.
    auto* mover = static_cast<NWorld::CUnit*>(actor);
    NAI::SUnitPosition target;
    bool found = false;
    for (int heading = 0; heading < 8 && !found; ++heading) {
        const float angle = heading * FP_2PI / 8;
        vector<NAI::SPathPlace> around;
        network->GetNearPlaces(SSphere(origin.GetCP() + CVec3(std::cos(angle), std::sin(angle), 0) * 19.f, 4.f), &around);
        for (const auto& place : around) {
            const auto candidate = NAI::GetUnitPos(place, network);
            const float distance = fabs(candidate.GetCP() - origin.GetCP());
            if (distance < 16.f || distance > 22.f) continue;
            vector<NAI::SPathPlace> goal{place};
            CPtr<NAI::CPath> route(NWorld::FindPath(network, mover, origin.pos.p, goal, mover, false, NAI::PF_DEFAULT,
                false, false, true));
            if (IsValid(route) && !route->points.empty()) {
                target = candidate;
                found = true;
                break;
            }
        }
    }
    Require(found, "the fixture has no reachable place at approach range");
    NAI::SPosition stop, flank, attack;
    Require(NAI::GetRoundUpPlaces(actor, target, &stop, &flank, &attack, true),
        "the approach fails even without a fallen ally");

    NAI::SPosition body = origin.pos;
    if (mode == 1) {
        // Retail planning rejects its first candidate here and gives up.
        const CVec3 onLine = origin.GetCP() + (target.GetCP() - origin.GetCP()) * 0.4f;
        vector<NAI::SPathPlace> nearby;
        network->GetNearPlaces(SSphere(onLine, 2.f), &nearby);
        Require(!nearby.empty(), "the direct line has no walkable place for the fallen ally");
        body = NAI::GetPos(nearby.front(), network);
    }
    NAI::SUnitPosition lying = origin;
    lying.pos = body;
    auto* ally = world->AddUnitInGame(body.p, NRPG::CreateUnit(NDb::GetPers(103)), actor->GetTBSPlayer());
    Require(IsValid(ally) && actor->GetDiplomacyState(ally) == NDb::DS_ALLY, "the fixture needs a friendly unit");
    ally->GetUnitRPG()->GetRPGUnit()->Kill();
    ally->Die(false, false);
    ally->SetPosition(lying);
    ally->animator.AlignTime();
    ally->animator.PlaceUnit(lying);
    Require(!ally->CanFight(), "the friendly unit did not fall");
    CVec3 corpse;
    ally->GetRealUnitPosition(&corpse);
    const vector<CVec3> points{corpse};

    if (mode == 0) {
        Require(!NAI::GetRoundUpPlaces(actor, target, &stop, &flank, &attack, true),
            "an ally on the unit's own tile did not block every safe approach");
        vector<CPtr<NAI::CTaskCommand>> commands;
        NAI::RouteAddRoundUp(actor, nullptr, target, NAI::RUN, commands, true);
        Require(std::any_of(commands.begin(), commands.end(), [](const auto& command) {
            return dynamic_cast<NAI::CTaskCommandGoto*>(command.GetPtr()) != nullptr;
        }), "the AI stayed in place next to a fallen ally instead of approaching");
        return;
    }
    Require(NAI::GetRoundUpPlaces(actor, target, &stop, &flank, &attack, true),
        "the AI found no approach around a fallen ally on the direct line");
    auto* unit = mover;
    auto pathTo = [&](const NAI::SPathPlace& from, const NAI::SPathPlace& to) {
        vector<NAI::SPathPlace> targets{to};
        return CPtr<NAI::CPath>(NWorld::FindPath(network, unit, from, targets, unit, false, NAI::PF_DEFAULT,
            false, false, true));
    };
    auto toFlank = pathTo(origin.pos.p, flank.p);
    Require(IsValid(toFlank) && !toFlank->points.empty() && !NAI::IsNear(network, *toFlank, points, 4.f),
        "the chosen flank route passes the fallen ally");
    auto toAttack = pathTo(toFlank->points.back(), attack.p);
    Require(IsValid(toAttack) && !toAttack->points.empty() && !NAI::IsNear(network, *toAttack, points, 4.f),
        "the chosen attack route passes the fallen ally");
}

void AIPlaceSourcePolicy(const char* databasePath, const char* resourcePath, int mode)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    auto* actor = MovementPolicyActor(world);
    auto* ai = NAI::GetAIUnit(actor);
    auto* network = world->GetPathNetwork();
    const auto origin = actor->GetPosition();
    Require(IsValid(ai) && ai->GetAIUnitState(), "place policy fixture needs a native planning unit");
    if (mode == 0) {
        ai->GetAIUnitState()->pEnemy = nullptr;
        CObj<NAI::IAIActionPlaceSource> source = NAI::CreateAttackPlaceSource(ai, 14, false);
        vector<NAI::SPlaceWithAP> places;
        source->Prepare();
        source->GetPlaces(&places);
        Require(places.empty(), "attack source offered the current tile without a confirmed target");
        return;
    }
    if (mode == 1) {
        struct Probe : NAI::CAIActionPlaceSource {
            OBJECT_NOCOPY_METHODS(Probe)
        public:
            Probe() = default;
            explicit Probe(NAI::IAIUnit* unit) : CAIActionPlaceSource(unit) {}
            void Prepare() override {}
            using CAIActionPlaceSource::IsPassable;
        } probe(ai);
        Require(probe.IsPassable(network, origin.pos.p), "candidate passability rejected the actor's own position");
        vector<NAI::SPathPlace> nearby;
        network->GetNearPlaces(SSphere(origin.GetCP(), 15.f), &nearby);
        for (auto place : nearby) {
            for (int direction = 0; direction < 8; ++direction) {
                place.SetPose(NAI::CM_LAY);
                place.SetDirection(direction);
                if (network->GetPassability(place) == NAI::AIP_CANNOT_LAY) {
                    Require(probe.IsPassable(network, place), "AI discarded a partially passable native candidate");
                    return;
                }
            }
        }
        Require(false, "place policy fixture found no restricted prone anchor");
        return;
    }
    if (mode == 2) {
        CObj<NAI::CTaskCommandGoto> step = new NAI::CTaskCommandGoto(origin.pos, true);
        step->SetUnitServer(actor);
        step->Do();
        auto path = std::find_if(step->Commands.begin(), step->Commands.end(), [](const auto& entry) {
            return dynamic_cast<NWorld::CCmdPath*>(entry.GetPtr()) != nullptr;
        });
        Require(path != step->Commands.end() && static_cast<NWorld::CCmdPath*>(path->GetPtr())->bCanFindNotExact,
            "native investigation route requires the exact destination tile");
        return;
    }
    if (mode == 4) {
        auto* ally = world->AddUnitInGame(origin.pos.p, NRPG::CreateUnit(NDb::GetPers(103)), actor->GetTBSPlayer());
        Require(IsValid(ally) && actor->GetDiplomacyState(ally) == NDb::DS_ALLY,
            "ally avoidance requires a native friendly corpse");
        ally->GetUnitRPG()->GetRPGUnit()->Kill();
        ally->Die(false, false);
        ally->SetPosition(origin);
        ally->animator.AlignTime();
        ally->animator.PlaceUnit(origin);
        Require(!ally->CanFight(), "ally avoidance fixture still has a combat-capable unit");
        NAI::SPosition stop, flank, attack;
        Require(!NAI::GetRoundUpPlaces(actor, origin, &stop, &flank, &attack, true),
            "native route did not avoid the grounded ally");
        ally->animator.BeTaken(actor, nullptr, ally);
        Require(ally->animator.GetCorpseCarrier() == actor, "native body did not retain its carrier");
        Require(NAI::GetRoundUpPlaces(actor, origin, &stop, &flank, &attack, true),
            "native route treated the carried body as a ground obstacle");
        return;
    }
    world->GivePlayerTurn(actor->GetTBSPlayer());
    actor->GetUnitRPG()->StartNewTurn(origin.GetCP());
    actor->GetUnitRPG()->SpendAP(actor->GetAP() - 3);
    ai->SetAP(40, 52);
    Require(actor->GetAP() == 3 && ai->GetMaxAP() == 52, "cover fixture needs distinct live and planning AP");
    if (mode == 5) {
        CObj<NAI::CUnitArea> area = new NAI::CUnitArea(actor, origin.pos.p, 26, NAI::RUN);
        Require(area->Prepare(), "guard fixture could not prepare its native post area");
        auto investigation = origin.pos.p;
        ai->SetAP(3, 52);
        const bool withLiveBudget = NAI::GetCheckPosition(ai, area, origin.pos, &investigation);
        const auto liveChoice = investigation;
        ai->SetAP(26, 52);
        const bool planned = NAI::GetCheckPosition(ai, area, origin.pos, &investigation);
        Require(withLiveBudget == planned && (!withLiveBudget || investigation == liveChoice),
            "guard investigation used the speculative AP balance instead of live AP");
        return;
    }
    CObj<NAI::IAIActionPlaceSource> source = NAI::CreateOnePlacePlaceSource(ai, origin.pos.p, true);
    vector<NAI::SPlaceWithAP> places;
    NAI::SAIState state;
    state.pWorld = world.GetPtr();
    state.pPlayer = actor->GetPlayer();
    auto* oldState = ai->GetAIState();
    ai->SetAIState(&state);
    ai->GetAIUnitState()->pEnemy = nullptr;
    source->Prepare();
    source->GetPlaces(&places);
    ai->SetAIState(oldState);
    Require(places.size() == 1 && places.front().nUnitAP == 3,
        "defensive stance priced a native candidate using its maximum AP");
}

void AICannonCandidatePosition(const char* databasePath, const char* resourcePath)
{
    auto fixture = MakeNativeCannonFixture(databasePath, resourcePath);
    auto* actor = fixture.actor.GetPtr();
    auto* ai = NAI::GetAIUnit(actor);
    auto* world = fixture.world.GetPtr();
    auto* map = world->GetAIMap();
    auto* network = world->GetPathNetwork();
    auto* cannon = fixture.cannon.GetPtr();
    const auto candidate = actor->GetPosition();
    Require(IsValid(ai) && ai->GetAIUnitState(), "cannon fixture needs a native decision unit");
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    auto enemy = std::find_if(units.begin(), units.end(), [&](const auto& unit) {
        return IsValid(unit) && unit->CanFight() && IsValid(NAI::GetAIUnit(unit)) &&
            actor->GetDiplomacyState(unit) == NDb::DS_ENEMY;
    });
    Require(enemy != units.end(), "cannon fixture needs a live hostile");
    auto* target = enemy->GetPtr();
    vector<NAI::SPathPlace> positions;
    const CVec3 gun = cannon->GetPosition();
    network->GetNearPlaces(SSphere(gun, 9.f), &positions);
    auto targetPlace = std::find_if(positions.begin(), positions.end(), [&](auto& place) {
        place.SetPose(NAI::CM_STAND);
        const CVec3 delta = NAI::SPosition(place, network).GetCP() - gun;
        return fabs(delta.z) < 1.f && fabs(delta) > 5.5f && network->IsPassable(place) && !network->IsLocked(place) &&
            NWorld::CanAttackWithCannon(cannon, gun + delta + CVec3(0, 0, 0.7f)) == NWorld::UCR_OK;
    });
    Require(targetPlace != positions.end(), "no usable hostile position in the authored cannon firing arc");
    auto enemyPosition = target->GetPosition();
    enemyPosition.pos.p = *targetPlace;
    network->Unlock(target);
    target->SetPosition(enemyPosition);
    target->animator.AlignTime();
    target->animator.PlaceUnit(enemyPosition);
    MarkNewDGFrame();
    map->Sync();
    CVec3 body;
    Require(map->GetUnitHLPos(&body, map->GetHull(target), NAI::HL_BODY) &&
        NWorld::CanAttackWithCannon(cannon, body) == NWorld::UCR_OK,
        "cannon fixture did not produce a damageable real hostile");
    auto* state = ai->GetAIUnitState();
    auto* hostile = NAI::GetAIUnit(target);
    state->AddEnemy(hostile);
    state->pEnemy = hostile;
    state->pPossibleEnemy = nullptr;
    CObj<NAI::CAIDockWithHGAction> dock = new NAI::CAIDockWithHGAction(ai);
    const int cost = actor->GetUnitRPG()->GetActionAP(candidate.GetPose(), NRPG::AC_APPROACH_CANNON);
    const NAI::SPlaceWithAP from(candidate, cost);
    NAI::CAIDockWithHGAction::SInfo control;
    dock->GetInfoInner(from, &control);
    Require(control.bCanDo && control.pGun == cannon, "cannon approach does not fit the budget from its own tile");
    NAI::SPosition elevated;
    Require(NAI::MakeFlyPos(candidate.GetCP() + CVec3(0, 0, 20.f), network, &elevated),
        "cannon fixture could not isolate the actor's live position from the candidate");
    auto live = candidate;
    live.pos = elevated;
    actor->SetPosition(live);
    ai->SetPosition(live);
    NAI::CAIDockWithHGAction::SInfo score;
    dock->GetInfoInner(from, &score);
    Require(score.bCanDo && score.pGun == cannon, "AI priced the cannon approach from the actor's live position");
}

static void AIContactMembership(const char* databasePath, const char* resourcePath, int kind, int check)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    NWorld::CUnitServer *actor = nullptr, *hostile = nullptr, *friendly = nullptr;
    NAI::IAIUnit* owner = nullptr;
    for (const auto& unit: units) {
        auto* ai = NAI::GetAIUnit(unit);
        if (IsValid(unit) && unit->CanFight() && unit->IsAIUnit() && IsValid(ai)) {
            actor = unit.GetPtr(); owner = ai; break;
        }
    }
    Require(actor && owner, "contact membership fixture has no native AI owner");
    for (const auto& unit: units) {
        if (!IsValid(unit) || unit.GetPtr() == actor || !unit->CanFight() || !IsValid(NAI::GetAIUnit(unit))) continue;
        if (actor->GetDiplomacyState(unit) == NDb::DS_ENEMY) hostile = unit.GetPtr();
        else friendly = unit.GetPtr();
    }
    Require(hostile && friendly, "contact membership fixture needs native hostile and friendly units");
    // SetPosition legitimately publishes world visibility events, promoting suspects
    // in the owner's actual state. Isolate only the pose-refresh consumer so that
    // those separate, working callbacks cannot replace the cache under test.
    NAI::SAIUnitState refreshState;
    auto* state = check == 1 ? &refreshState : owner->GetAIUnitState();
    if (check == 1) state->SetUnit(owner);
    Require(state != nullptr, "contact membership fixture has no threat state");
    state->enemies.data.units.clear(); state->enemies.data.positions.clear();
    state->possibleEnemies.data.units.clear(); state->possibleEnemies.data.positions.clear();
    state->allies.data.units.clear(); state->allies.data.positions.clear();
    auto* list = kind == 0 ? &state->enemies : kind == 1 ? &state->possibleEnemies : &state->allies;
    auto* selected = kind == 0 ? &state->pEnemy : kind == 1 ? &state->pPossibleEnemy : &state->pAlly;
    auto* target = kind == 2 ? friendly : hostile;
    auto* contact = NAI::GetAIUnit(target);
    auto* other = NAI::GetAIUnit(kind == 2 ? hostile : friendly);
    const auto original = target->GetPosition(), actorPosition = actor->GetPosition();
    const int ap = actor->GetRPG()->GetAP(), hp = actor->GetUnitRPG()->GetTotalVP();
    auto add = [&](NAI::IAIUnit* unit) {
        if (kind == 0) state->AddEnemy(unit);
        else if (kind == 1) state->AddPossibleEnemy(unit);
        else state->AddAlly(unit);
    };
    auto remove = [&](NAI::IAIUnit* unit) {
        if (kind == 0) state->RemoveEnemy(unit);
        else if (kind == 1) state->RemovePossibleEnemy(unit);
        else state->RemoveAlly(unit);
    };
    auto cached = [&]() {
        auto it = list->data.positions.find(contact);
        return it != list->data.positions.end() && it->second == target->GetPosition();
    };
    list->nLock = 0; list->bModified = false;
    state->selfModified.data = state->selfModified.bModified = false;
    if (check == 0) {
        add(contact);
        std::printf("contact kind=%d members=%zu poses=%zu\n", kind, list->data.units.size(), list->data.positions.size());
        Require(list->data.units.size() == 1 && cached() && list->bModified,
            "adding native AI contact failed to record its complete current pose");
        CStructureNetworkContext references;
        references.externalReferences = true; references.include = [](CObjectBase*) { return false; };
        references.ids[contact] = 1; references.refs[1] = contact;
        auto* network = original.pos.pNet.GetPtr();
        Require(network != nullptr, "contact pose has no native navigation network");
        references.ids[network] = 2; references.refs[2] = network; references.nextID = 100;
        CMemoryStream saved;
        { CStructureSaver writer(saved, CStructureSaver::WRITE, &references); writer.Add(2, &list->data); }
        NAI::SUnitsAndPositions restored;
        saved.Seek(0);
        { CStructureSaver reader(saved, CStructureSaver::READ, &references); reader.Add(2, &restored); }
        Require(restored.units.size() == 1 && restored.units.front().GetPtr() == contact
                && restored.positions.size() == 1 && restored.positions.find(contact)->second == original,
            "native contact cache round trip lost unit identity, network, pose or run flag");
        // Old saves can contain the member list but no populated pose map.
        restored.positions.clear(); list->data = restored; list->bModified = false;
        add(contact);
        Require(list->bModified && cached() && list->data.units.size() == 1,
            "refreshing a legacy member-only contact failed to rebuild its missing pose cache");
    } else if (check == 1) {
        list->data.units.push_back(contact); list->data.positions[contact] = original;
        auto noChange = [&]() {
            list->bModified = false; add(contact);
            Require(!list->bModified && list->data.units.size() == 1 && cached(),
                "unchanged AI contact dirtied its collection or duplicated its membership");
        };
        noChange();
        auto plan = original.pos; plan.p.SetDirection((plan.p.GetDirection()+3)&7);
        contact->SetPosition(plan);
        Require(target->GetPosition() == original, "planning control moved the native server");
        noChange();
        for (int change = 0; change != 4; ++change) {
            auto moved = target->GetPosition();
            if (change == 0) moved.pos.p.SetDirection((moved.pos.p.GetDirection()+1)&7);
            if (change == 1) moved.SetPose(moved.GetPose() == NAI::CRAWL ? NAI::CROUCH : NAI::CRAWL);
            if (change == 2) moved.bRun = !moved.bRun;
            if (change == 3) list->data.positions[contact].pos.pNet = nullptr;
            if (change != 3) target->SetPosition(moved);
            list->bModified = false; add(contact);
            Require(list->bModified && cached() && list->data.units.size() == 1,
                "AI contact refresh missed live direction/pose/run/network changes");
            noChange();
        }
        list->nLock = 2;
        auto moved = target->GetPosition(); moved.bRun = !moved.bRun; target->SetPosition(moved);
        list->bModified = false; add(contact);
        Require(!list->bModified && cached() && list->nLock == 2,
            "locked contact refresh lost the new pose or synthesized a dirty mark");
        list->bModified = true; add(contact);
        Require(list->bModified && list->nLock == 2, "unchanged contact erased a pre-existing locked dirty mark");
        list->nLock = 0;
        target->SetPosition(original);
    } else if (check == 2) {
        list->data.units = {contact, other};
        list->data.positions[contact] = original; list->data.positions[other] = other->GetUnitPosition();
        *selected = other; remove(contact);
        Require(list->data.units.size() == 1 && list->data.positions.size() == 1
                && list->data.positions.find(contact) == list->data.positions.end()
                && list->data.positions.find(other) != list->data.positions.end()
                && selected->GetPtr() == other && list->bModified && !state->IsModified(),
            "removing AI contact retained its pose cache or changed the unrelated selected contact");
        list->bModified = false; *selected = contact; remove(contact);
        Require(!list->bModified && !IsValid(*selected) && !state->IsModified(),
            "removing an absent AI contact dirtied the collection or retained a consumed selection");
        *selected = other; list->bModified = false; remove(other);
        Require(list->data.units.empty() && list->data.positions.empty() && !IsValid(*selected) && list->bModified,
            "removing the last AI contact retained membership, pose or selection");
    } else {
        add(other);
        Require(list->data.units.empty() && list->data.positions.empty() && !list->bModified,
            "AI contact membership accepted a unit with incompatible diplomacy");
        add(nullptr); add(owner);
        Require(list->data.units.empty() && !list->bModified, "AI contact membership accepted null or itself");
        state->SetUnit(nullptr); add(contact); state->SetUnit(owner);
        Require(list->data.units.empty() && !list->bModified, "ownerless threat state accepted a contact");
        CObj<NAI::AIUnitFixture> missingServer = new NAI::AIUnitFixture;
        add(missingServer);
        Require(list->data.units.empty() && !list->bModified, "contact membership accepted a missing native server");
        if (kind == 1) {
            state->enemies.data.units.push_back(contact);
            add(contact);
            Require(list->data.units.empty() && !list->bModified, "confirmed hostile was also accepted as a possible enemy");
            state->enemies.data.units.clear();
        }
        target->MakeUnconscious(VNULL3, true, false);
        Require(!target->CanFight(), "inactive contact control remained fight-capable");
        add(contact);
        Require(list->data.units.empty() && list->data.positions.empty() && !list->bModified,
            "AI contact membership accepted an incapacitated unit");
    }
    Require(actor->GetRPG()->GetAP() == ap && actor->GetUnitRPG()->GetTotalVP() == hp
            && actor->GetPosition() == actorPosition, "contact bookkeeping changed owner AP, HP or position");
}

static void AIReactionResetContacts()
{
    CObj<NAI::AIUnitFixture> contact = new NAI::AIUnitFixture;
    NAI::SAIUnitState state;
    state.enemies.data.units.push_back(contact.GetPtr());
    state.possibleEnemies.data.units.push_back(contact.GetPtr());
    state.allies.data.units.push_back(contact.GetPtr());
    state.knownCorpses.push_back(contact.GetPtr());
    state.pEnemy = state.pPossibleEnemy = state.pAlly = contact.GetPtr();
    state.bHelpCalled = state.bScared = true;
    CObj<NAI::IAIEvent> event = NAI::CreateAIUpdateEvent();
    event->Modify(&state);
    Require(state.IsModified(), "AI update event did not arm a reaction before reset");
    state.Reset();
    Require(state.enemies.data.units.size() == 1 && state.possibleEnemies.data.units.size() == 1
            && state.allies.data.units.size() == 1 && state.pEnemy == contact.GetPtr()
            && state.pPossibleEnemy == contact.GetPtr() && state.pAlly == contact.GetPtr()
            && state.knownCorpses.size() == 1 && state.bHelpCalled && state.bScared,
        "consuming an AI reaction notification erased contacts or morale state");
    Require(!state.IsModified(), "AI notification reset failed to consume its boolean value");
}

static void AIReactionValueLatch(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, false, &game);
    vector<CPtr<NWorld::CUnit>> units;
    world->GetAllUnits(&units);
    NAI::IAIUnit* actor = nullptr;
    for (auto& entry: units) {
        auto* unit = dynamic_cast<NWorld::CUnitServer*>(entry.GetPtr());
        if (!unit || !unit->CanFight()) continue;
        auto* ai = NAI::GetAIUnit(unit);
        if (ai && ai->IsUnderAIControl() && IsValid(ai->GetReaction())) { actor = ai; break; }
    }
    Require(actor != nullptr, "reaction fixture has no AI-controlled actor with a reaction");
    auto* state = actor->GetAIUnitState();
    auto* reaction = actor->GetReaction();
    auto restoreLatch = [&](bool value, bool dirty, int locks) {
        CMemoryStream saved;
        { CStructureSaver writer(saved, CStructureSaver::WRITE);
          writer.Add(2, &locks); writer.Add(3, &dirty); writer.Add(4, &value); }
        saved.Seek(0);
        { CStructureSaver reader(saved, CStructureSaver::READ); state->selfModified.operator&(reader); }
    };
    restoreLatch(true, false, 1);
    Require(actor->GetReactionForUpdate() == reaction,
        "AI reaction pump ignored a restored notification value when its tracking flag was clear");
    Require(actor->GetReactionForUpdate() == nullptr && !state->selfModified.bModified,
        "AI reaction pump repeated a consumed value or dirtied a locked tracking flag");
    CObj<NAI::IAIEvent> event = NAI::CreateAIUpdateEvent();
    event->Modify(state);
    Require(actor->GetReactionForUpdate() == reaction && actor->GetReactionForUpdate() == nullptr,
        "AI update event did not deliver exactly one notification under a tracking lock");
    restoreLatch(false, true, 0);
    Require(actor->GetReactionForUpdate() == nullptr,
        "AI reaction pump treated a dirty tracking flag as a new notification");
    actor->SetReaction(reaction);
    Require(actor->GetReactionForUpdate() == reaction && actor->GetReactionForUpdate() == nullptr,
        "installing an AI reaction did not arm and consume exactly one notification");
}

static void IdleAI(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath);
    std::vector<CPtr<NWorld::CUnit>> units;
    world->GetAllUnits(&units);
    NWorld::CUnitServer* actor = nullptr;
    NAI::CAICommander* commander = nullptr;
    for (auto& entry : units) {
        auto* unit = dynamic_cast<NWorld::CUnitServer*>(entry.GetPtr());
        if (!unit || !unit->CanFight()) continue;
        unit->GetUnitRPG()->GetRPGUnit()->SetCheat(NRPG::CHEAT_NOAI, true);
        if (!actor) {
            commander = dynamic_cast<NAI::CAICommander*>(unit->GetPlayer()->GetCommander());
            if (commander) actor = unit;
        }
    }
    Require(actor && commander, "mission fixture contains no AI actor");
    world->GivePlayerTurn(dynamic_cast<NWorld::CPlayer*>(actor->GetPlayer()));
    Require(!world->IsRealTime() && !world->IsSequence() && !world->IsAction(), "AI fixture is not idle in its turn");
    actor->GetUnitRPG()->GetRPGUnit()->SetCheat(NRPG::CHEAT_NOAI, false);
    auto* ai = commander->GetAIUnit(actor);
    Require(ai != nullptr, "AI actor wrapper missing");
    auto original = actor->GetPosition();
    auto inactive = original;
    inactive.pos.p.SetPose(NAI::CM_INACTIVE);
    for (int routine = 0; routine < 4; ++routine) {
        CObj<NAI::CAIRouteLogic> route = new NAI::CAIRouteLogic(ai);
        route->SetCircled(true);
        if (routine == 1) route->AddCommand(new NAI::CTaskCommandChangePose(NAI::WALK));
        if (routine == 2) route->AddCommand(new NAI::CTaskCommandGoto(original.pos));
        if (routine == 3) route->AddCommand(new NAI::CTaskCommandRoaming(original.pos.p, 1));
        route->AddCommand(new NAI::CTaskCommandWait(100));
        route->AddCommand(new NAI::CTaskCommandChangeDirection(0));
        ai->SetLogic(route);
        actor->SetTemporaryPosition(original);
        Require(!commander->IsEndOfTurn(), "normal AI route was incorrectly skipped");
        actor->SetTemporaryPosition(inactive);
        if (routine == 3) {
            vector<NAI::SPathPlace> reachable;
            NAI::GetNearestPlaces(actor, inactive.pos.p, 1, NAI::WALK, &reachable);
            Require(reachable.empty(), "inactive roaming fixture unexpectedly has a legal move");
        }
        Require(commander->IsEndOfTurn() == (routine != 2),
            routine == 2 ? "a route with movement was incorrectly skipped"
            : routine == 3 ? "inactive roaming with no legal move blocks the AI turn"
            : "inactive stationary AI route blocks the end of turn");
    }
    actor->SetTemporaryPosition(original);
}

static void RoamingUsesCurrentPosition(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath);
    list<CPtr<NWorld::CUnitServer>> units;
    world->GetAllUnits(&units);
    auto* network = world->GetPathNetwork();
    const int radius = 10;
    for (auto actor : units) {
        if (!IsValid(actor) || !actor->CanFight()) continue;
        auto* owner = actor->GetTBSPlayer();
        if (!owner || !dynamic_cast<NAI::CAICommander*>(owner->GetCommander())) continue;
        world->GivePlayerTurn(owner);
        auto current = actor->GetPosition();
        vector<NAI::SPathPlace> nearby;
        NAI::GetNearestPlaces(actor, current.pos.p, radius, NAI::WALK, &nearby);
        std::printf("roaming fixture actor=%d pose=%d AP=%d nearby=%zu\n",
            actor->GetUnitRPG()->GetRPGPersID(), int(current.pos.p.GetPose()), actor->GetAP(), nearby.size());
        if (nearby.empty()) continue;
        vector<NAI::SPathPlace> distant;
        network->GetNearPlaces(SSphere(current.GetCP(), 20.f), &distant);
        for (auto stored : distant) {
            if (!stored.IsIntegral() || stored.IsFinal()) continue;
            stored.SetPose(NAI::CM_STAND);
            stored.SetMoving(0);
            if (!network->IsPassable(stored) || fabs2(NAI::SPosition(stored, network).GetCP() - current.GetCP()) < 16.f)
                continue;

            CObj<NAI::CTaskCommandRoaming> step = new NAI::CTaskCommandRoaming(stored, radius);
            step->SetUnitServer(actor);
            const auto wishPose = actor->GetWishPose();
            const auto ap = actor->GetAP();
            auto random = GlobalGameRandom();
            auto destination = nearby[random.Get(static_cast<unsigned>(nearby.size()))];
            destination.SetPose(NAI::CM_STAND);
            step->Do();
            CObj<NWorld::CCmd> command = step->GetCommand();
            auto* path = dynamic_cast<NWorld::CCmdPath*>(command.GetPtr());
            Require(path && path->ptDst.p == destination, "AI roaming searched around the saved origin instead of the current position");
            auto used = GlobalGameRandom();
            Require(actor->GetPosition() == current && actor->GetAP() == ap && actor->GetWishPose() == wishPose &&
                used.Get() == random.Get(), "planning a roaming step changed the actor or consumed extra random draws");
            return;
        }
    }
    Require(false, "roaming fixture lacks a moving actor with two valid, disjoint origins");
}

void CombatInterruptHandover(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    auto* owner = actor->GetTBSPlayer();
    vector<CPtr<NWorld::CPlayer>> players;
    world->GetPlayersList(&players);
    const auto other = std::find_if(players.begin(), players.end(), [&](const auto& player) {
        return IsValid(player) && player.GetPtr() != owner;
    });
    auto* ai = NAI::GetAIUnit(actor);
    Require(IsValid(ai) && other != players.end(), "combat handover fixture needs a real AI wrapper and two players");
    world->GivePlayerTurn(owner);
    actor->GetUnitRPG()->StartNewTurn(actor->GetPosition().GetCP());
    Require(actor->GetAP() > 5, "combat fixture cannot begin planning with its native AP");
    CObj<NAI::CAIAttackLogic> logic = new NAI::CAIAttackLogic(ai);
    struct CombatSnapshot {
        int ap = -1;
        int operator&(CStructureSaver& reader) { reader.Add(9, &ap); return 0; }
    };
    auto savedAP = [&] {
        CombatSnapshot snapshot;
        CStructureNetworkContext refs;
        auto fields = BorrowedObjectFields(logic, &refs);
        CStructureSaver reader(fields, CStructureSaver::READ, &refs);
        reader.Add(2, &snapshot);
        return snapshot.ap;
    };
    logic->Think();
    Require(logic->IsThinking(), "native combat job did not enter its planning cycle");
    world->OnPassControlNotify(other->GetPtr());
    Require(!logic->IsThinking() && savedAP() == actor->GetAP(), "interrupt handover left the previous combat plan running");
    logic->Think();
    Require(logic->IsThinking(), "combat logic could not begin the next planning cycle");
    world->OnPassControlNotify(owner);
    Require(!logic->IsThinking() && savedAP() == 0, "returning interrupt control retained the previous AP snapshot");
}

static void RemovedSelectedAIContact(int kind)
{
    CObj<ThreatOwnerFixture> owner = new ThreatOwnerFixture;
    CObj<NAI::AIUnitFixture> first = new NAI::AIUnitFixture, second = new NAI::AIUnitFixture;
    auto& state = owner->threat;
    state.SetUnit(owner);
    auto* selected = kind == 0 ? &state.pEnemy : kind == 1 ? &state.pPossibleEnemy : &state.pAlly;
    auto* collection = kind == 0 ? &state.enemies : kind == 1 ? &state.possibleEnemies : &state.allies;
    auto remove = [&](NAI::IAIUnit* unit) {
        if (kind == 0) state.RemoveEnemy(unit);
        else if (kind == 1) state.RemovePossibleEnemy(unit);
        else state.RemoveAlly(unit);
    };
    collection->data.units = {first.GetPtr(), second.GetPtr()}; *selected = first.GetPtr();
    state.selfModified.data = false;
    collection->bModified = false;
    remove(second);
    Require(selected->GetPtr() == first.GetPtr() && collection->data.units.size() == 1,
        "removing an unrelated AI contact cleared the selected contact");
    Require(collection->bModified && !state.selfModified.data,
        "removing an unrelated contact lost collection invalidation or reported a new threat");
    collection->bModified = false;
    remove(first);
    Require(!IsValid(*selected), "removing the selected AI contact left a stale target for subsequent reactions");
    Require(collection->data.units.empty() && collection->bModified && !state.selfModified.data,
        "removing a selected contact lost collection invalidation or synthesized a threat change");
    // Removal must also clear a selected reference absent from the member list,
    // as can happen while an event consumes a contact with updates deferred.
    *selected = second.GetPtr();
    remove(second);
    Require(!IsValid(*selected) && !state.selfModified.data,
        "removing an already-consumed AI contact retained its selected reference");
}

class ThreatActionProbe: public NAI::CAIAction
{
    OBJECT_NOCOPY_METHODS(ThreatActionProbe);
public:
    explicit ThreatActionProbe(NAI::IAIUnit* unit = nullptr): CAIAction(unit) {}
    using NAI::CAIAction::GetEnemy;
    void Do(NAI::CAILog*) const override {}
    bool ComparePlaces(const NAI::SPlaceWithAP&, const NAI::SPlaceWithAP&) const override { return false; }
    bool CanDo(const NAI::SPlaceWithAP&) override { return false; }
    void ResetInfoHash() override {}
};

class ThreatPlaceSourceProbe: public NAI::CAIActionPlaceSource
{
    OBJECT_NOCOPY_METHODS(ThreatPlaceSourceProbe);
public:
    explicit ThreatPlaceSourceProbe(NAI::IAIUnit* unit = nullptr): CAIActionPlaceSource(unit) {}
    using NAI::CAIActionPlaceSource::GetEnemy;
    void Prepare() override {}
};

static void OwnedAIEnemySelection(bool placeSource)
{
    CObj<ThreatOwnerFixture> owner = new ThreatOwnerFixture;
    CObj<NAI::AIUnitFixture> first = new NAI::AIUnitFixture, second = new NAI::AIUnitFixture;
    NAI::SAIState shared;
    owner->shared = &shared;
    owner->threat.pEnemy = first.GetPtr();
    shared.SetCurrentAIEnemy(second);
    CObj<ThreatActionProbe> action = new ThreatActionProbe(owner);
    CObj<ThreatPlaceSourceProbe> source = new ThreatPlaceSourceProbe(owner);
    auto selected = [&]() { return placeSource ? source->GetEnemy() : action->GetEnemy(); };
    Require(selected() == first.GetPtr(), "AI action selected another unit's shared target instead of its own contact");
    shared.SetCurrentAIEnemy(nullptr);
    Require(selected() == first.GetPtr(), "clearing the shared chooser context erased the acting unit's target");
    owner->threat.pEnemy = second.GetPtr();
    shared.SetCurrentAIEnemy(first);
    Require(selected() == second.GetPtr(), "AI action did not follow a change to its own threat target");
    owner->shared = nullptr;
    Require(selected() == second.GetPtr(), "own target lookup required a shared commander context");
    owner->threat.pEnemy = nullptr;
    Require(selected() == nullptr, "cleared own contact fell back to a shared target");
    owner->exposeThreat = false;
    Require(selected() == nullptr, "AI unit without a threat-state implementation was not handled safely");
    Require(owner->sharedReads == 0, "own-target lookup queried shared commander state");
    owner->Invalidate();
    Require(selected() == nullptr, "own-target lookup queried an invalid AI unit");
}
}

S2_TEST(UpstreamAIEmptyPanzerkleinApproach, Game()) { AIPanzerkleinPolicy(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAIEmptyPanzerkleinSkill, Game()) { AIPanzerkleinPolicy(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIPanzerkleinActionGate, Game()) { AIPanzerkleinPolicy(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAIPanzerkleinSuicideCharge, Game()) { AIPanzerkleinPolicy(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIAttackRequiresContact, Game()) { AIPlaceSourcePolicy(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAICandidatePassability, Game()) { AIPlaceSourcePolicy(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIDefensiveLiveAP, Game()) { AIPlaceSourcePolicy(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAIGuardInvestigationLiveAP, Game()) { AIPlaceSourcePolicy(t.Database(), t.Resources(), 5); }
S2_TEST(UpstreamAIInvestigateCarriedAlly, Game()) { AIPlaceSourcePolicy(t.Database(), t.Resources(), 4); }
S2_TEST(UpstreamAIInvestigationPartialPath, Game()) { AIPlaceSourcePolicy(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIRoundUpBesideCorpse, Game()) { AIRoundUpAroundCorpse(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAIRoundUpAroundCorpse, Game()) { AIRoundUpAroundCorpse(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAICannonCandidatePosition, Game()) { AICannonCandidatePosition(t.Database(), t.Resources()); }
S2_TEST(UpstreamAICommandReadiness, Game()) { AILogicReadiness(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIPauseDepth, Game()) { AILogicReadiness(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAISavedLoopUnits, Game()) { AILogicReadiness(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIMoveCommandPolicy, Game()) { AICommandLogPolicy(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAIRetailSpendAPRecord, Game()) { AICommandLogPolicy(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAISupportedModeCommand, Game()) { AICommandLogPolicy(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIBulletHullPerception, Game()) { AIContactPerception(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamAILossInSequence, Game()) { AIContactPerception(t.Database(), t.Resources(), false); }
S2_TEST_CASES(UpstreamDefaultDeploymentRoute, 0, 2, Game()) { DefaultDeploymentRoute(t.Database(), t.Resources(), t.Case()); }
S2_TEST(UpstreamAISnipeLegacyAP, Game()) { AISnipeCommandAP(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAISnipePreciseAP, Game()) { AISnipeCommandAP(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAISnipeReplacedRefresh, Game()) { AISnipeCommandAP(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAISnipeRetainedRefresh, Game()) { AISnipeCommandAP(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAICancelMountedGunner, Game()) { CancelMountedGunner(t.Database(), t.Resources()); }
S2_TEST(UpstreamScriptedFearReaction, Game()) { ScriptedFearReaction(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamScriptedPanicReaction, Game()) { ScriptedFearReaction(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamAIJobBoundedCredit) { AIJobScheduler(3); }
S2_TEST(UpstreamAIJobDuplicateRemoval) { AIJobScheduler(1); }
S2_TEST(UpstreamAIJobExternalCompletion) { AIJobScheduler(0); }
S2_TEST(UpstreamAIJobInvalidPriority) { AIJobScheduler(2); }
S2_TEST(UpstreamAIAlarmWithoutRoute, Game().InGameDirectory().Timeout(60)) { AIAlarmWithoutRoute(t.Database(), t.Resources()); }
S2_TEST(UpstreamAIWeaponSwitchDrawFromBareHands, Game()) { AIWeaponSwitchOrder(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIWeaponSwitchStowToBareHands, Game()) { AIWeaponSwitchOrder(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIWeaponSwitchSwap, Game()) { AIWeaponSwitchOrder(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAISelfHealingBandagedHealth, Game()) { SelfHealingWithBandagedHealth(t.Database(), t.Resources()); }
S2_TEST(UpstreamMapDeploymentAIReactions, Game()) { MapDeploymentReactions(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamMapDeploymentSequenceReactions, Game()) { MapDeploymentReactions(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamAIReactionResetContacts) { AIReactionResetContacts(); }
S2_TEST(UpstreamAIReactionValueLatch, Game().InGameDirectory().Timeout(60)) { AIReactionValueLatch(t.Database(), t.Resources()); }
S2_TEST(UpstreamAIEventCollectionLocks, Game().InGameDirectory().Timeout(60)) { AIEventCollectionLocks(t.Database(), t.Resources()); }
S2_TEST(UpstreamAIImmediateEventDispatch, Game().InGameDirectory().Timeout(60)) { AIContactEventDispatch(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAIReactionContactEdits, Game().InGameDirectory().Timeout(60)) { AIContactEventDispatch(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIWorldSightingDispatch, Game().InGameDirectory().Timeout(60)) { AIContactEventDispatch(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIImmediateEventGuards, Game().InGameDirectory().Timeout(60)) { AIContactEventDispatch(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAIContactCacheEnemy, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 0, 0); }
S2_TEST(UpstreamAIContactCachePossible, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 1, 0); }
S2_TEST(UpstreamAIContactCacheAlly, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 2, 0); }
S2_TEST(UpstreamAIContactRefreshEnemy, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 0, 1); }
S2_TEST(UpstreamAIContactRefreshPossible, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 1, 1); }
S2_TEST(UpstreamAIContactRefreshAlly, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 2, 1); }
S2_TEST(UpstreamAIContactRemoveEnemy, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 0, 2); }
S2_TEST(UpstreamAIContactRemovePossible, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 1, 2); }
S2_TEST(UpstreamAIContactRemoveAlly, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 2, 2); }
S2_TEST(UpstreamAIContactEligibilityEnemy, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 0, 3); }
S2_TEST(UpstreamAIContactEligibilityPossible, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 1, 3); }
S2_TEST(UpstreamAIContactEligibilityAlly, Game().InGameDirectory().Timeout(60)) { AIContactMembership(t.Database(), t.Resources(), 2, 3); }
S2_TEST(UpstreamRestoredAIEventOwner, Game().InGameDirectory().Timeout(60)) { AIEventOwnerBinding(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamFreshAIEventOwner, Game().InGameDirectory().Timeout(60)) { AIEventOwnerBinding(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamLegacyAIEventOwner, Game().InGameDirectory().Timeout(60)) { AIEventOwnerBinding(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamRemovedSelectedEnemy) { RemovedSelectedAIContact(0); }
S2_TEST(UpstreamAICombatInterruptHandover, Game()) { CombatInterruptHandover(t.Database(), t.Resources()); }
S2_TEST(UpstreamRemovedSelectedPossible) { RemovedSelectedAIContact(1); }
S2_TEST(UpstreamRemovedSelectedAlly) { RemovedSelectedAIContact(2); }
S2_TEST(UpstreamOwnedAIActionEnemy) { OwnedAIEnemySelection(false); }
S2_TEST(UpstreamOwnedAIPlaceEnemy) { OwnedAIEnemySelection(true); }
S2_TEST(UpstreamAIIdle, Game().InGameDirectory().Timeout(60)) { IdleAI(t.Database(), t.Resources()); }
S2_TEST(UpstreamAIRoamingCurrentPosition, Game().InGameDirectory().Timeout(60)) { RoamingUsesCurrentPosition(t.Database(), t.Resources()); }
}
