#pragma once
#include "Core/Simulation.h"
#include "IO/Commands/CreateMap.hpp"

namespace Features
{
	class CreateMapCmdHandler : public Core::ICommandHandler<sw::io::CreateMap> 
	{
	public:
		void Apply(Core::Simulation&, const sw::io::CreateMap&) override;
	};
}