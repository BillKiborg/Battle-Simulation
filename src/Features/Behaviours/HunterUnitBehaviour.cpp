#include "HunterUnitBehaviour.h"
#include "Core/Simulation.h"
#include "Core/Common.h"

namespace Features
{
	void HunterUnitBehaviour::EvaluateMovement(Core::Simulation& sim, const Core::UnitContext& unitCtx, std::vector<Core::Intent>& intentsBuffer)
	{
		if (!unitCtx.destinationPosition_)
		{
			return;
		}

		if (!unitCtx.range_)
		{
			assert(false && "[Critical] unitCtx is corruption");
			return;
		}

		const auto enemiesInFightRange = sim.GetEnemiesInRange(unitCtx.unitId_, 1, 1);
		const auto enemiesInFireRange = sim.GetEnemiesInRange(unitCtx.unitId_, 2, *unitCtx.range_);
		if (!enemiesInFightRange.empty() || !enemiesInFireRange.empty())
		{			
			return;
		}		

		int64_t dx = static_cast<int64_t>(unitCtx.destinationPosition_->x_) - unitCtx.position_.x_;
		int64_t dy = static_cast<int64_t>(unitCtx.destinationPosition_->y_) - unitCtx.position_.y_;

		Core::Position nextPos = unitCtx.position_;
		if (dx > 0)
		{
			++nextPos.x_;
		}
		else if (dx < 0)
		{
			--nextPos.x_;
		}
		else if (dy > 0)
		{
			++nextPos.y_;
		}
		else if (dy < 0)
		{
			--nextPos.y_;
		}

		Core::Intent intent{unitCtx.unitId_, Core::Intent::IntentType::Move};	
		intent.destinationPoint_ = nextPos;
		intentsBuffer.emplace_back(std::move(intent));
	}

	void HunterUnitBehaviour::EvaluateCombat(Core::Simulation& sim, const Core::UnitContext& unitCtx, std::vector<Core::Intent>& intentsBuffer)
	{
		if (!unitCtx.range_)
		{
			assert(false && "[Critical] unitCtx is corruption");
			return;
		}

		const auto enemiesInFightRange = sim.GetEnemiesInRange(unitCtx.unitId_, 1, 1);
		if (!enemiesInFightRange.empty())
		{
			const auto enemyId = Core::GetRandom(enemiesInFightRange);
			if (!enemyId)
			{
				assert(false && "[Critical] there is not enemyId");
				return;
			}

			Core::Intent intent{
				unitCtx.unitId_,
				Core::Intent::IntentType::Fight,
			};
			intent.damage_ = *unitCtx.strength_;
			intent.attackTarget_ = *enemyId;
			intentsBuffer.emplace_back(std::move(intent));
			return;
		}

		const auto enemiesInFireRange = sim.GetEnemiesInRange(unitCtx.unitId_, 2, *unitCtx.range_);
		if (!enemiesInFireRange.empty())
		{
			const auto enemyId = Core::GetRandom(enemiesInFireRange);

			if (!enemyId)
			{
				assert(false);
				return;
			}

			Core::Intent intent{unitCtx.unitId_, Core::Intent::IntentType::Fight};
			intent.damage_ = *unitCtx.strength_;
			intent.attackTarget_ = *enemyId;
			intentsBuffer.emplace_back(std::move(intent));
		}
	}
}
