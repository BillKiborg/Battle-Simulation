#pragma once

#include "Core/Simulation.h"
#include "IO/Commands/SpawnSwordsman.hpp"

namespace Features
{
	class SpawnSwordsmanCmdHandler : public Core::ICommandHandler<sw::io::SpawnSwordsman>
	{
	public:
		void Apply(Core::Simulation&, const sw::io::SpawnSwordsman& cmdData) override;
	};
}