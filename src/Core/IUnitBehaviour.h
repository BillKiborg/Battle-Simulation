#pragma once
#include <vector>

namespace Core
{
	class Simulation;
	struct UnitContext;
	struct Intent;

	class IUnitBehaviour
	{
	public:
		virtual ~IUnitBehaviour() = default;
		virtual void EvaluateMovement(Simulation&, const UnitContext&, std::vector<Intent>& intentsBuffer) = 0;
		virtual void EvaluateCombat(Simulation&, const UnitContext&, std::vector<Intent>& intentsBuffer) = 0;
	};
}