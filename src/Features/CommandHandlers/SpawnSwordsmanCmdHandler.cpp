#include "SpawnSwordsmanCmdHandler.h"

#include "Features/UnitTypes.h"
#include "Features/Behaviours/SwordsmanUnitBehaviour.h"
#include "Core/Common.h"

#include <assert.h>

namespace Features
{
	void SpawnSwordsmanCmdHandler::Apply(Core::Simulation& simulation, const sw::io::SpawnSwordsman& cmdData)
	{
		Core::Position position{cmdData.x, cmdData.y};
		Core::UnitContext unitContext(cmdData.unitId, UnitTypes::Swordsman, position);

		unitContext.hp_ = cmdData.hp;
		unitContext.strength_ = cmdData.strength;
		unitContext.occupiesCell_ = true;

		unitContext.behaviour_ = simulation.GetUnitBehaviour<SwordsmanUnitBehaviour>();

		if (!simulation.SpawnUnit(unitContext))
		{
			assert(false && "[Warning] unit is not spawned");
		}
	}
}