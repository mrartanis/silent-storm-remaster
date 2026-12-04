#pragma once

#if defined(_WIN32)
#include "../../Main/StdAfx.h"
#else
#include "../../FileIO/StdAfx.h"
#include "../../FileIO/BasicChunk1.h"
#include "../../Misc/Geom.h"
#endif

#include "TestFramework.h"

namespace NRPG { class CGlobalGame; class CUnit; }
namespace NWorld { class CWorld; class CUnitServer; }

namespace UpstreamTests
{
CMemoryStream BorrowedObjectFields(CObjectBase* object, CStructureNetworkContext* references);
void RestoreSinglePerk(NRPG::CUnit* unit, int id);
CObj<NWorld::CWorld> FixtureWorld(const char* databasePath, const char* resourcePath,
    bool deployParty = false, CObj<NRPG::CGlobalGame>* retainedGame = nullptr, int variantID = 810,
    NWorld::CWorld* (*factory)(NRPG::CGlobalGame*) = nullptr);
NWorld::CUnitServer* MovementPolicyActor(NWorld::CWorld* world);
}
