#include "NativeCannonFixture.h"
#include "../../Main/GAnimFormat.h"
#include "../../Main/GAnimPath.h"
#include "../../Main/GAnimTerrain.h"
#include "../../Main/wUICommands.h"
#include "../../Main/wUnitMove.h"
#include "../../Main/wUnitQueue.h"
#include "../../Main/aiPath.h"
#include "../../Main/aiGrid.h"
#include "../../Main/aiLocker.h"
#include <cmath>
#include <cstring>
#include <stdexcept>

namespace UpstreamTests
{
namespace
{
void AnimationPathSmoothingOrder()
{
    using NAnimation::CPathInterpolator;
    const vector<CVec3> controls = {CVec3(0x1.833e14p+1f, 0, 0), CVec3(0x1.8146e0p+1f, 0, 0),
        CVec3(0x1.84c0dcp+1f, 0, 0)};
    CObj<CPathInterpolator> path = new CPathInterpolator(controls);
    CMemoryStream fields;
    { CStructureSaver writer(fields, CStructureSaver::WRITE); path->operator&(writer); }
    fields.Seek(0);
    vector<CPathInterpolator::SPathPoint> points;
    { CStructureSaver reader(fields, CStructureSaver::READ); reader.Add(1, &points); }
    Require(points.size() == 5 && points.front().ptPos == controls.front() && points.back().ptPos == controls.back(),
        "path smoothing fixture did not preserve the two endpoints in one subdivision");
    Require(points[2].ptPos.x == 0x1.822f14p+1f,
        "animation path smoothing stored the wrong center at the retail rounding boundary");
}

void ClipFrameDuration(const char* databasePath, const char* resourcePath)
{
    auto fixture = MakeNativeCannonFixture(databasePath, resourcePath);
    auto* skeleton = fixture.actor->animator.GetSkeletonAnimator();
    auto* record = NDb::GetAnimation(4437);
    Require(IsValid(record) && IsValid(skeleton), "clip duration fixture needs an authored runtime clip and skeleton");
    record->fSpeed = 1.f;
    CObj<NAnimation::CAnimation> clip = skeleton->CreateAnimation(record, 1000);
    Require(IsValid(clip), "native skeleton could not load the duration test clip");
    CStructureNetworkContext refs;
    auto fields = BorrowedObjectFields(clip, &refs);
    CDGPtr<CPtrFuncBase<NAnimation::CFileAnimationInfo>> payload;
    { CStructureSaver reader(fields, CStructureSaver::READ, &refs); reader.Add(5, &payload); }
    payload.Refresh();
    auto* info = payload->GetValue();
    Require(IsValid(info) && info->hdr.fLength > 0, "native duration test clip has no authored frame length");
    const float length = info->hdr.fLength;
    for (int milliseconds = 200; milliseconds < 1500; ++milliseconds) {
        float rate = std::nextafter(length * 1000.f / milliseconds, 0.f);
        for (int step = 0; step < 4; ++step, rate = std::nextafter(rate, rate + 1.f)) {
            const STime expected = STime((length / rate) * 1000.f);
            const STime previous = STime((length * 1000.f) / rate);
            if (expected == previous)
                continue;
            info->hdr.fFrameRate = rate;
            CObj<NAnimation::CAnimation> retimed = skeleton->CreateAnimation(record, 1000);
            Require(IsValid(retimed) && retimed->GetTime() == expected && clip->GetOriginalTime() == expected,
                "native clip constructor or duration query used the old multiply-before-divide order");
            return;
        }
    }
    Require(false, "authored clip length did not supply a distinguishing frame rate");
}

void ItemActivationAndSingleStep(const char* databasePath, const char* resourcePath, bool step)
{
    auto fixture = MakeNativeCannonFixture(databasePath, resourcePath);
    auto* actor = fixture.actor.GetPtr();
    auto& animator = actor->animator;
    auto position = actor->GetPosition();
    const auto type = step ? NDb::CAnimation::MOVE_ONE_STEP : NDb::CAnimation::GET_BACKPACK;
    CDBPtr<NDb::CSkeleton> skeleton;
    CMemoryStream fields;
    CStructureNetworkContext refs;
    refs.include = [](CObjectBase*) { return false; };
    { CStructureSaver writer(fields, CStructureSaver::WRITE, &refs); animator.operator&(writer); }
    fields.Seek(0);
    { CStructureSaver reader(fields, CStructureSaver::READ, &refs); reader.Add(31, &skeleton); }
    auto* clip = NDb::GetAnimation(4437);
    Require(IsValid(skeleton) && IsValid(clip), "animation fixture needs a native skeleton and playable clip");
    clip->nPoseWeaponFlags = NDb::CAnimation::POSE_STAND |
        (step ? (0x7fffffff & ~NDb::CAnimation::POSE_STAND) : NDb::CAnimation::WEAPON_PISTOL);
    clip->nClassSexFlags = 0x7fffffff & ~NDb::CAnimation::BOSS;
    clip->fRndWeight = 1.f;
    clip->szParams.clear();
    clip->pSide = nullptr;
    skeleton->pAnimations[type].anims = {clip};
    if (!step) {
        auto* unarmed = NDb::GetAnimation(4438);
        Require(IsValid(unarmed), "activation fixture needs a different unarmed control clip");
        unarmed->nPoseWeaponFlags = NDb::CAnimation::POSE_STAND | NDb::CAnimation::WEAPON_NONE;
        unarmed->nClassSexFlags = clip->nClassSexFlags;
        unarmed->fRndWeight = 1.f;
        unarmed->szParams.clear();
        unarmed->pSide = nullptr;
        for (auto& entry : skeleton->pAnimations) {
            auto& candidates = entry.second.anims;
            candidates.erase(std::remove_if(candidates.begin(), candidates.end(), [&](const auto& candidate) {
                return candidate == clip || candidate == unarmed;
            }), candidates.end());
        }
        skeleton->pAnimations[type].anims = {clip, unarmed};
    }

    vector<CObj<CObjectBase>> before;
    for (auto* node : NativeAnimationNodes(animator.GetSkeletonAnimator()))
        before.emplace_back(node);

    if (step) {
        CRay ray;
        ray.ptOrigin = position.GetCP();
        ray.ptDir = CVec3(1, 0, 0);
        animator.Attack(position, ray, false, true);
        Require(animator.IsAiming(), "single-step fixture did not enter its native aimed pose");
        animator.StartMove(false);
        auto next = position;
        next.pos.p.SetXY(position.pos.p.GetX() + 1, position.pos.p.GetY());
        animator.EndMove(position, next, true, false);
    } else {
        animator.SetActiveItem(false);
        animator.SetWeaponAnimation(NDb::WT_DEFAULT);
        animator.PlaceUnit(position);
        animator.ActivateItem(position, false, true, NDb::BELT_L1, NDb::WT_PISTOL);
    }
    const auto nodes = NativeAnimationNodes(animator.GetSkeletonAnimator());
    Require(std::any_of(nodes.begin(), nodes.end(), [&](auto* node) {
        auto* animation = dynamic_cast<NAnimation::CAnimation*>(node);
        return animation && animation->GetRecordID() == clip->GetRecordID() &&
            std::none_of(before.begin(), before.end(), [&](const auto& previous) { return previous == node; });
    }), "native activation or single-step queue lost its selected animation");
    if (step)
        Require(animator.IsAiming(), "the native single-step clip cleared the aimed posture");
}

void MovementEndBeforeTransition(const char* databasePath, const char* resourcePath, bool climb)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    auto from = actor->GetPosition().pos.p;
    auto walk = from;
    walk.SetXY(from.GetX() + 1, from.GetY());
    walk.SetMoving(1);
    auto transition = walk;
    transition.SetPose(climb ? NAI::CM_INACTIVE : NAI::CM_CROUCH);
    if (climb)
        transition.SetXY(walk.GetX() + 1, walk.GetY());
    CObj<NAI::CPath> path = new NAI::CPath;
    path->pNet = world->GetPathNetwork();
    path->points = {from, walk, transition};
    CObj<NWorld::CCommandExecute> move = NWorld::CreateSimpleMoveExecutor(actor, path, NAI::PF_USE_POSEDIR,
        NWorld::ITEM_NO_MATTER, false);
    Require(IsValid(move), "native movement could not convert the test path into commands");
    CStructureNetworkContext queueRefs;
    auto queuedFields = BorrowedObjectFields(move, &queueRefs);
    list<CObj<NWorld::CCommand>> queue;
    { CStructureSaver reader(queuedFields, CStructureSaver::READ, &queueRefs); reader.Add(2, &queue); }
    vector<int> order;
    for (const auto& cmd : queue)
        order.push_back(pSSClasses->GetObjectTypeID(cmd.GetPtr()));
    constexpr int moveID = 0x02731142, endID = 0x12541120;
    const int transitionID = climb ? 0x12681160 : 0x13151130;
    const auto walking = std::find(order.begin(), order.end(), moveID);
    const auto finalizing = std::find(order.begin(), order.end(), endID);
    const auto changing = std::find(order.begin(), order.end(), transitionID);
    Require(walking != order.end() && changing != order.end() && walking < changing,
        "native movement queue lacks the walking and transition commands in the fixture");
    Require(walking < finalizing && finalizing < changing && (climb || finalizing == walking + 1) &&
        std::count(order.begin(), order.end(), endID) == 1,
        "native movement must finalize the walk before climbing or changing stance");
}

void ObjectApproachBoneOwnership(const char* databasePath, const char* resourcePath)
{
    CObj<NRPG::CGlobalGame> game;
    auto world = FixtureWorld(databasePath, resourcePath, true, &game, 4517);
    for (const auto& entry : world->GetObjectsForHarness()) {
        auto* object = dynamic_cast<NWorld::CAnimObjectServerBase*>(entry.GetPtr());
        if (!IsValid(object))
            continue;
        vector<CVec3> bones;
        object->GetApproachPts(&bones);
        for (const auto& anchor : bones) {
            const CVec3 ground = anchor - CVec3(0, 0, 0.4f);
            if (ground.z < 0.f)
                continue;
            const auto overlapping = std::count_if(bones.begin(), bones.end(), [&](const auto& bone) {
                return fabs2(ground - bone) < sqr(3 * FP_GRID_STEP) && bone.z >= ground.z - 0.25f;
            });
            if (overlapping < 2 || std::count_if(bones.begin(), bones.end(), [&](const auto& bone) {
                return sqr(bone.x - anchor.x) + sqr(bone.y - anchor.y) < 1e-4f;
            }) != 1)
                continue;
            CObj<NAI::CPathNetwork> network = new NAI::CPathNetwork;
            network->CreateLayer(8, 8, CVec2(ground.x - 3 * FP_GRID_STEP, ground.y - 3 * FP_GRID_STEP), 0.f, 0);
            network->Freeze(true);
            auto& tiles = network->GetLayer(0)->tiles;
            tiles.FillEvery(NAI::STile{});
            auto& tile = tiles[3][3];
            tile.nHeight = NAI::GetIHeight(ground.z);
            tile.nPassable = NAI::CP_STAND | NAI::CP_CROUCH;
            tile.nFlags = NAI::TF_STAND_PASSABLE;
            tile.nMoveStand = tile.nMoveCrouch = 0xff;
            vector<NAI::SPathPlace> approaches;
            object->GetApproaches(&approaches, network);
            Require(!approaches.empty() && std::all_of(approaches.begin(), approaches.end(), [](const auto& place) {
                return place.GetX() == 3 && place.GetY() == 3;
            }), "native multi-bone object did not find the only passable approach tile");
            Require(approaches.size() == 1 && approaches.front().GetPose() == NAI::CM_CROUCH,
                "one approach tile was assigned to several nearby interaction bones");
            return;
        }
    }
    Require(false, "fixture scene has no authored object with overlapping interaction bones");
}

void UnoccupiedPKSkeleton(const char* databasePath, const char* resourcePath)
{
    auto world = FixtureWorld(databasePath, resourcePath, true);
    auto* actor = MovementPolicyActor(world);
    NDb::CRPGPers* persona = nullptr;
    CDBIterator<NDb::CRPGPers> rows(*NDatabase::GetTable<NDb::CRPGPers>());
    while (!persona && rows.MoveNext()) {
        auto* candidate = rows.Get();
        if (IsValid(candidate->pPanzerklein) && IsValid(candidate->pModel) &&
            IsValid(candidate->pBaseValue) && candidate->pPanzerklein->nMaxVP > 0)
            persona = candidate;
    }
    Require(IsValid(persona), "skeleton type fixture needs an authored Panzerklein shell");
    auto* network = world->GetPathNetwork();
    vector<NAI::SPathPlace> nearby;
    network->GetNearPlaces(SSphere(actor->GetPosition().GetCP(), 15.f), &nearby);
    auto placement = std::find_if(nearby.begin(), nearby.end(), [&](auto& point) {
        point.SetPose(NAI::CM_STAND);
        return network->IsPassable(point) && !network->IsLocked(point) && NAI::IsBigLockerPlacePassable(network, point);
    });
    Require(placement != nearby.end(), "skeleton type fixture needs a free native heavy footprint");
    auto* shell = world->AddUnitInGame(*placement, NRPG::CreateUnit(persona), nullptr);
    Require(IsValid(shell) && shell->IsEmptyPK(), "the actual spawn did not create an empty Panzerklein");
    struct AnimatorSnapshot {
        bool pk = false;
        int operator&(CStructureSaver& reader) { reader.Add(38, &pk); return 0; }
    };
    struct UnitBodySnapshot {
        AnimatorSnapshot animator;
        int operator&(CStructureSaver& reader) { reader.Add(19, &animator); return 0; }
    };
    auto usesPKSkeleton = [](NWorld::CUnitServer* unit) {
        CStructureNetworkContext refs;
        auto fields = BorrowedObjectFields(unit, &refs);
        UnitBodySnapshot state;
        CStructureSaver reader(fields, CStructureSaver::READ, &refs);
        reader.Add(2, &state);
        return state.animator.pk;
    };
    Require(!usesPKSkeleton(actor), "ordinary soldier should keep its original skeleton type");
    Require(usesPKSkeleton(shell), "new empty Panzerklein entered the ordinary human animation state");
}

struct AimTurnSample
{
    CVec3 direction;
    STime duration;
};

AimTurnSample FindAimTurnSample(const CVec3& reference)
{
    for (int milliseconds = 300; milliseconds < 1800; ++milliseconds) {
        const double angle = double(milliseconds) / 1250.0;
        const float horizontal = float(std::cos(angle));
        float vertical = std::nextafter(float(std::sin(angle)), 0.f);
        for (int sample = 0; sample < 3; ++sample) {
            const CVec3 direction(reference.x * horizontal, reference.y * horizontal, vertical);
            CVec3 unit = direction;
            Normalize(&unit);
            const double turn = std::asin(double(fabs(reference ^ unit)));
            const STime expected = STime(turn * 1250.0);
            const STime previous = STime(turn / float(0.8f) * 1000.0);
            if (expected == previous + 1)
                return {direction, expected};
            vertical = std::nextafter(vertical, 1.f);
        }
    }
    throw std::runtime_error("native aim turn fixture lacks a ray straddling the millisecond boundary");
}

void AimTurnDuration(const char* databasePath, const char* resourcePath, int mode)
{
    auto fixture = MakeNativeCannonFixture(databasePath, resourcePath);
    auto* actor = fixture.actor.GetPtr();
    auto& animator = actor->animator;
    auto* cannon = fixture.cannon.GetPtr();
    const auto position = actor->GetPosition();
    if (mode >= 2) {
        fixture.world->GivePlayerTurn(actor->GetTBSPlayer());
        CObj<NWorld::CCmdCannon> order = new NWorld::CCmdCannon(cannon);
        CObj<NWorld::CExecCannon> entry = new NWorld::CExecCannon(actor, cannon, true, order);
        Require(entry->CanDoIt(position) == NWorld::UCR_OK, "native aim turn fixture cannot mount its cannon");
        entry->Run();
        fixture.world->GetTime()->Set(animator.GetTimeEnd());
        entry->AnimationFinished();
        Require(animator.GetCannon() == cannon, "native aim turn fixture lost its mounted cannon");
    }
    const float heading = mode >= 2 ? cannon->GetDirection() : position.GetDirection();
    CVec3 reference(std::cos(heading), std::sin(heading), 0);
    CRay ray;
    ray.ptOrigin = position.GetCP();
    if (mode < 2) {
        ray.ptDir = reference;
        animator.Attack(position, ray, false, true);
        Require(animator.IsAiming(), "native actor did not enter its authored aim animation");
        if (mode == 0) {
            Normalize(&reference);
        } else {
            animator.StartMove(true);
            animator.EndMove(position, position, false, false);
            Require(animator.IsAiming(), "native strafe stop did not preserve aimed posture");
        }
    }
    const auto sample = FindAimTurnSample(reference);
    ray.ptDir = sample.direction;
    if (mode < 2) {
        const STime start = animator.GetTimeEnd();
        animator.Attack(position, ray, false, true);
        const STime padding = mode == 1 ? 300 : 0;
        Require(animator.GetTimeEnd() == start + sample.duration + padding,
            "native aim preparation ended one millisecond before its retail animation time");
        return;
    }

    if (mode == 3)
        animator.Attack(position, ray);
    auto* body = cannon->GetSkeletonAnimator();
    const auto before = NativeCannonAnimationClips(body);
    vector<CObj<NAnimation::CAnimation>> existing;
    for (auto* clip : before)
        existing.emplace_back(clip);
    const STime start = animator.GetTimeEnd();
    if (mode == 3)
        animator.LeaveCannon(position);
    else
        animator.Attack(position, ray);
    const auto type = mode == 3 ? NDb::CAnimation::POSE : NDb::CAnimation::ATTACK_LD;
    for (auto* clip : NativeCannonAnimationClips(body)) {
        const auto* record = NDb::GetAnimation(clip->GetRecordID());
        if (!record || record->nType != type || std::find(before.begin(), before.end(), clip) != before.end())
            continue;
        CStructureNetworkContext refs;
        auto fields = BorrowedObjectFields(clip, &refs);
        STime actual = 0;
        { CStructureSaver reader(fields, CStructureSaver::READ, &refs); reader.Add(7, &actual); }
        Require(actual == start + sample.duration,
            "native cannon aim or return pose began one millisecond before its retail animation time");
        return;
    }
    Require(false, "native cannon aim turn did not schedule its authored animation");
}

void AttackAnimationFallback(const char* databasePath, const char* resourcePath, int mode)
{
    auto fixture = MakeNativeCannonFixture(databasePath, resourcePath);
    auto* actor = fixture.actor.GetPtr();
    auto& animator = actor->animator;
    auto position = actor->GetPosition();
    CDBPtr<NDb::CSkeleton> skeleton;
    CMemoryStream fields;
    CStructureNetworkContext refs;
    refs.include = [](CObjectBase*) { return false; };
    { CStructureSaver writer(fields, CStructureSaver::WRITE, &refs); animator.operator&(writer); }
    fields.Seek(0);
    { CStructureSaver reader(fields, CStructureSaver::READ, &refs); reader.Add(31, &skeleton); }
    Require(skeleton, "attack animation fixture has no native skeleton");

    CRay ray;
    ray.ptOrigin = position.GetCP();
    ray.ptDir = CVec3(0.8f, 0.f, 0.6f);
    if (mode == 0) {
        Require(!animator.IsAiming() && skeleton->pAnimations.erase(NDb::CAnimation::ATTACK) == 1,
            "attack fallback fixture could not remove the real attack clip choices");
        animator.Attack(position, ray, false, true);
        CMemoryStream after;
        { CStructureSaver writer(after, CStructureSaver::WRITE, &refs); animator.operator&(writer); }
        after.Seek(0);
        CVec3 aim;
        bool strafing = false;
        { CStructureSaver reader(after, CStructureSaver::READ, &refs); reader.Add(16, &strafing); reader.Add(21, &aim); }
        Require(animator.IsAiming() && strafing && fabs2(aim - ray.ptDir) < 1e-6f,
            "missing native firing animation discarded the aim direction or strafe state");
        return;
    }

    NDb::CAnimation* record = nullptr;
    if (mode == 1) {
        const auto& clips = skeleton->pAnimations[NDb::CAnimation::ATTACK].anims;
        for (const auto& clip : clips) {
            if (clip->szParams == "Height1" && clip->fRndWeight > 0) {
                record = clip;
                break;
            }
        }
        Require(record, "attack fixture lacks a native low strike clip");
        position.SetPose(NAI::CRAWL);
        animator.PlaceUnit(position);
    } else {
        record = NDb::GetAnimation(0x925);
        Require(record && record->nType == NDb::CAnimation::ATTACK, "native special attack record is missing");
    }
    record->nPoseWeaponFlags = 0x7fffffff;
    record->nClassSexFlags = 0x7fffffff & ~NDb::CAnimation::BOSS;
    record->pSide = nullptr;
    skeleton->pAnimations[NDb::CAnimation::ATTACK].anims = {record};
    auto* graph = animator.GetSkeletonAnimator();
    if (mode == 1)
        animator.CloseAttack(position, NAI::BH_TOP);
    else
        animator.Attack(position, ray, false, true);

    bool hasClip = false;
    bool usesCrawlTerrain = false;
    for (auto* node : NativeAnimationNodes(graph)) {
        if (auto* clip = dynamic_cast<NAnimation::CAnimation*>(node))
            hasClip |= clip->GetRecordID() == record->GetRecordID();
        usesCrawlTerrain |= dynamic_cast<NAnimation::CATerrainCrawl*>(node) != nullptr;
    }
    Require(hasClip, "native attack path did not schedule its low or special clip");
    if (mode == 2)
        Require(usesCrawlTerrain, "native special attack did not use the crawl terrain transform");
}

void MovementPresentationGuards(const char* databasePath, const char* resourcePath, int mode)
{
    NativeCannonFixture fixture;
    if (mode == 1) {
        fixture.world = FixtureWorld(databasePath, resourcePath, true, &fixture.game);
        fixture.actor = MovementPolicyActor(fixture.world);
    } else {
        fixture = MakeNativeCannonFixture(databasePath, resourcePath);
    }
    auto* actor = fixture.actor.GetPtr();
    auto* world = fixture.world.GetPtr();
    world->GivePlayerTurn(actor->GetTBSPlayer());
    actor->GetUnitRPG()->StartNewTurn(actor->GetPosition().GetCP());
    auto* cannon = fixture.cannon.GetPtr();
    CObj<NWorld::CCmdCannon> command = new NWorld::CCmdCannon(cannon);
    CObj<NWorld::CExecCannon> mounted = new NWorld::CExecCannon(actor, cannon, true, command);
    if (mode != 1) {
        Require(mounted->CanDoIt(actor->GetPosition()) == NWorld::UCR_OK, "mounted movement fixture has no legal cannon order");
        mounted->Run();
        Require(actor->animator.GetCannon() == cannon, "mounted movement fixture did not mount its cannon");
    }
    auto from = actor->GetPosition().pos.p;
    CObj<NAI::CPath> path = new NAI::CPath;
    path->pNet = world->GetPathNetwork();
    path->points.push_back(from);
    if (mode == 1) {
        auto to = from;
        to.SetPose(NAI::CM_CROUCH);
        path->pNet->Unlock(actor);
        const auto pass = path->pNet->GetPassability(to);
        path->pNet->Lock(actor, from);
        Require(pass == NAI::AIP_YES, "movement fixture has no native crouch pose");
        path->points.push_back(to);
    }
    if (mode == 0) {
        CObj<NWorld::CExecQueue> queue = new NWorld::CExecQueue(actor);
        queue->AddExecutor(mounted);
        queue->SetNewPath(path, NAI::PF_USE_POSEDIR);
        Require(queue->GetFrontExecutor() == mounted.GetPtr(), "a new path displaced the mounted cannon executor");
        return;
    }

    while (CObj<NWorld::CUICmd> command = world->GetUICommand()) {}
    CObj<NWorld::CCommandExecute> move = NWorld::CreateSimpleMoveExecutor(actor, path, NAI::PF_USE_POSEDIR,
        NWorld::ITEM_NO_MATTER, true);
    Require(move, "movement fixture failed to create the actual path executor");
    move->Run();

    Require(actor->GetPosition().pos.p.GetPose() == NAI::CM_CROUCH, "stance fixture did not execute the native crouch step");
    int requests = 0;
    while (CObj<NWorld::CUICmd> command = world->GetUICommand()) {
        auto* camera = dynamic_cast<NWorld::CUICmdUnitCamera*>(command.GetPtr());
        if (camera && camera->pUnit == actor && camera->nPriority == NWorld::PR_UNIT_ACTION)
            ++requests;
    }
    Require(requests == 1, "native pose change did not issue exactly one action camera request");
}
}

S2_TEST(UpstreamObjectApproachBoneOwnership, Game()) { ObjectApproachBoneOwnership(t.Database(), t.Resources()); }
S2_TEST(UpstreamPocketActivationFlags, Game()) { ItemActivationAndSingleStep(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamSingleStepAim, Game()) { ItemActivationAndSingleStep(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamWalkEndsBeforeClimb, Game()) { MovementEndBeforeTransition(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamWalkEndsBeforePose, Game()) { MovementEndBeforeTransition(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamAnimationPathSmoothingOrder) { AnimationPathSmoothingOrder(); }
S2_TEST(UpstreamClipFrameDuration, Game()) { ClipFrameDuration(t.Database(), t.Resources()); }
S2_TEST(UpstreamUnoccupiedPKSkeleton, Game()) { UnoccupiedPKSkeleton(t.Database(), t.Resources()); }
S2_TEST_CASES(UpstreamAimTurnDuration, 0, 3, Game()) { AimTurnDuration(t.Database(), t.Resources(), t.Case()); }
S2_TEST(UpstreamAttackCrawlHeight, Game()) { AttackAnimationFallback(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAttackMissingClipAim, Game()) { AttackAnimationFallback(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAttackSpecialTerrain, Game()) { AttackAnimationFallback(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamMountedMoveKeepsExecutor, Game()) { MovementPresentationGuards(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamStanceChangeCamera, Game()) { MovementPresentationGuards(t.Database(), t.Resources(), 1); }
}
