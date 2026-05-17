#include "CreateMapCmdHandler.h"
#include "Core/World.h"

namespace Features
{
	void CreateMapCmdHandler::Apply(Core::Simulation& simulation, const sw::io::CreateMap& cmdData)
	{
		Core::Size size{cmdData.width, cmdData.height};
		simulation.CreateWorld(size);
	}
}