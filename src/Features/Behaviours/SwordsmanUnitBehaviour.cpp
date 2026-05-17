#include "SwordsmanUnitBehaviour.h"
#include "Core/Simulation.h"
#include "Core/Common.h"

namespace Features
{
	void SwordsmanUnitBehaviour::EvaluateMovement(Core::Simulation& sim, const Core::UnitContext& ctx, std::vector<Core::Intent>& intentsBuffer)
	{		
		auto enemies = sim.GetEnemiesInRange(ctx.unitId_, 1, 1);
		if (!enemies.empty())
		{
			return;
		}

		if (!ctx.destinationPosition_)
		{
			return;
		}		

		const auto& current = ctx.position_;
		const auto& target = *ctx.destinationPosition_;

		if (current == target)
		{
			return;
		}

		int dx = 0;
		int dy = 0;
		if (target.x_ > current.x_)
		{
			dx = 1;
		}
		else if (target.x_ < current.x_)
		{
			dx = -1;
		}

		if (target.y_ > current.y_)
		{
			dy = 1;
		}
		else if (target.y_ < current.y_)
		{
			dy = -1;
		}

		int nextX = static_cast<int>(current.x_) + dx;
		int nextY = static_cast<int>(current.y_) + dy;

		if (nextX < 0 || nextY < 0)
		{
			return;
		}

		Core::Intent intent{ctx.unitId_, Core::Intent::IntentType::Move};
		intent.destinationPoint_ = Core::Position(static_cast<uint32_t>(nextX), static_cast<uint32_t>(nextY));
		intentsBuffer.emplace_back(std::move(intent));
	}

	void SwordsmanUnitBehaviour::EvaluateCombat(Core::Simulation& sim, const Core::UnitContext& ctx, std::vector<Core::Intent>& intentsBuffer)
	{
		auto enemies = sim.GetEnemiesInRange(ctx.unitId_, 1, 1);
		if (!enemies.empty())
		{
			if (const auto randomEnemy = Core::GetRandom(enemies))
			{
				Core::Intent intent{ctx.unitId_, Core::Intent::IntentType::Fight};
				intent.attackTarget_ = randomEnemy->get();
				if (ctx.strength_)
				{
					intent.damage_ = ctx.strength_;
					intentsBuffer.emplace_back(std::move(intent));
				}				
				
			}			
		}
	}
}