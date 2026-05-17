#pragma once
#include "Core/IUnitBehaviour.h"

namespace Core
{
	class Simulation;
	struct UnitContext;
	struct Intent;
}

namespace Features
{
	class SwordsmanUnitBehaviour : public Core::IUnitBehaviour
	{
	public:
		void EvaluateMovement(Core::Simulation&, const Core::UnitContext&, std::vector<Core::Intent>& intentsBuffer) override;
		void EvaluateCombat(Core::Simulation&, const Core::UnitContext&, std::vector<Core::Intent>& intentsBuffer) override;
	};
}