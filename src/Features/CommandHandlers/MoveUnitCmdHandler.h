#pragma once
#include "Core/Simulation.h"
#include "IO/Commands/March.hpp"

namespace Features
{
	class MoveUnitCmdHandler : public Core::ICommandHandler <sw::io::March>
	{
	public:
		void Apply(Core::Simulation&, const sw::io::March& cmdData) override;
	};
}