#include "SpawnHunterCmdHandler.h"
#include "Core/UnitContext.h"
#include "Features/UnitTypes.h"
#include "Features/Behaviours/HunterUnitBehaviour.h"

#include <assert.h>

namespace Features
{
	void SpawnHunterCmdHandler::Apply(Core::Simulation& sim, const sw::io::SpawnHunter& cmdData)
	{
		const Core::Position newUnitPos{cmdData.x, cmdData.y};

		Core::UnitContext newUnitCtx{cmdData.unitId, Features::UnitTypes::Hunter, newUnitPos};
		newUnitCtx.behaviour_ = sim.GetUnitBehaviour<HunterUnitBehaviour>();
		newUnitCtx.hp_ = cmdData.hp;
		newUnitCtx.agility_ = cmdData.agility;
		newUnitCtx.strength_ = cmdData.strength;
		newUnitCtx.range_ = cmdData.range;

		if (!sim.SpawnUnit(newUnitCtx))
		{
			assert(false && "[Warning] unit is not spawned");
		}
	}
}