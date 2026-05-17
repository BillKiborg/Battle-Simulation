#include "MoveUnitCmdHandler.h"
#include "Core/Common.h"

namespace Features
{
	void MoveUnitCmdHandler::Apply(Core::Simulation& sim, const sw::io::March& cmdData)
	{
		Core::Position destination{cmdData.targetX, cmdData.targetY};
		sim.SetMoveDestination(cmdData.unitId, destination);
	}
}
