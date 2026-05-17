#pragma once
#include "Core/Simulation.h"
#include "IO/Commands/SpawnHunter.hpp"

namespace Features
{
	class SpawnHunterCmdHandler : public Core::ICommandHandler<sw::io::SpawnHunter>
	{
	public:
		void Apply(Core::Simulation&, const sw::io::SpawnHunter& cmdData) override;
	};
}