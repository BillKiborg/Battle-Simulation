#include "Simulation.h"
#include "IO/System/EventLog.hpp"
#include <assert.h>

namespace Core
{
	void Simulation::Run() 
	{
		tickCounter_ = 0;
		ApplyScenarioCommands();		
		EmitEvents();
		eventBuffer_.clear();	

		std::vector<Intent> intentsBuffer;

		std::cout << "Simulation Start\n";
		while (ShouldContinue())
		{			
			++tickCounter_;
			EvaluateMovementIntents(intentsBuffer);
			ResolveMovement(intentsBuffer);
			intentsBuffer.clear();
			EvaluateCombatIntents(intentsBuffer);
			ResolveCombat(intentsBuffer);
			intentsBuffer.clear();
			Cleanup();
			EmitEvents();
			eventBuffer_.clear();				
		}
		std::cout << "Simulation Finished\n";
	}	

	bool Simulation::ShouldContinue() const
	{
		// TODO:
		// Добавить условие: Нет юнитов способных ходить на текущем ходу
		return world_ && unitStateContexts_.size() > 1;
	}

	void Simulation::ApplyScenarioCommands() 
	{
		for (auto& commands : scenarioCommands_)
		{
			std::visit(
				[weakThis = weak_from_this()](auto&& cmd)
				{
					if (auto sharedThis = weakThis.lock())
					{
						using CommandT = std::decay_t<decltype(cmd)>;
						if (auto commandHandler = sharedThis->commandDispatcher_.get<ICommandHandler<CommandT>>())
						{
							commandHandler->Apply(*sharedThis.get(), cmd);
						}
						else
						{
							assert(false && "[Warning] CmdHandler is not register");							
						}
					}
				}, commands);
		}
	}

	void Simulation::EvaluateMovementIntents(std::vector<Intent>& intentsBuffer) 
	{
		for (auto& [_, unitContext] : unitStateContexts_)
		{
			if (auto unitBehaviour = unitContext.behaviour_)
			{
				unitBehaviour->EvaluateMovement(*this, unitContext, intentsBuffer);
			}
		}
	}

	void Simulation::ResolveMovement(std::vector<Intent>& intentsBuffer)
	{
		for (const auto& intent : intentsBuffer)
		{
			if (intent.type_ != Intent::IntentType::Move)
			{
				continue;
			}

			if (!intent.destinationPoint_)
			{
				assert(false && "Move intent without target point");
				continue;
			}

			auto unitCtxIt = unitStateContexts_.find(intent.unitId_);
			if (unitCtxIt == unitStateContexts_.end())
			{
				assert(false && "Intent references unknown unit");
				continue;
			}

			auto& [_, unitCtx] = *unitCtxIt;
			if (world_->TryMoveUnit(unitCtx, *intent.destinationPoint_))
			{
				unitCtx.position_ = *intent.destinationPoint_;

				sw::io::UnitMoved unitMovedEvent;
				unitMovedEvent.unitId = unitCtx.unitId_;
				unitMovedEvent.x = unitCtx.position_.x_;
				unitMovedEvent.y = unitCtx.position_.y_;
				eventBuffer_.emplace_back(std::move(unitMovedEvent));

				if (unitCtx.destinationPosition_ && unitCtx.position_ == *unitCtx.destinationPosition_)
				{
					unitCtx.destinationPosition_.reset();

					sw::io::MarchEnded marchEndedEvent;
					marchEndedEvent.unitId = unitCtx.unitId_;
					marchEndedEvent.x = unitCtx.position_.x_;
					marchEndedEvent.y = unitCtx.position_.y_;
					eventBuffer_.emplace_back(std::move(marchEndedEvent));
				}
			}
		}		
	}

	void Simulation::EvaluateCombatIntents(std::vector<Intent>& intentsBuffer) 
	{
		for (auto& [_, unitContext] : unitStateContexts_)
		{
			if (auto unitBehaviour = unitContext.behaviour_)
			{
				unitBehaviour->EvaluateCombat(*this, unitContext, intentsBuffer);
			}
		}
	}

	void Simulation::ResolveCombat(std::vector<Intent>& intentsBuffer) 
	{
		for (const auto& intent : intentsBuffer)
		{
			if (intent.type_ != Intent::IntentType::Fight)
			{
				assert(false && "intentsBuffer contains an invalid intent");
				continue;
			}

			if (!intent.attackTarget_ || !intent.damage_)
			{
				assert(false && "Fight intent is incomplete");
				continue;
			}

			auto attackerIt = unitStateContexts_.find(intent.unitId_);
			if (attackerIt == unitStateContexts_.end())
			{
				continue;
			}

			auto targetIt = unitStateContexts_.find(*intent.attackTarget_);
			if (targetIt == unitStateContexts_.end())
			{
				continue;
			}

			auto& [attackerId, attacker] = *attackerIt;
			auto& [targetId,target] = *targetIt;

			if (attacker.unitId_ == target.unitId_)
			{
				continue;
			}

			if (!target.hp_ || target.hp_ <= 0)
			{
				continue;
			}			
			
			*target.hp_ = (*target.hp_ > *intent.damage_) ? (*target.hp_ - *intent.damage_) : 0;

			sw::io::UnitAttacked simEvent;
			simEvent.attackerUnitId = attacker.unitId_;
			simEvent.targetUnitId = target.unitId_;
			simEvent.damage = *intent.damage_;
			simEvent.targetHp = *target.hp_;
			eventBuffer_.emplace_back(std::move(simEvent));
		}
	}

	void Simulation::Cleanup() 
	{		
		std::vector<const UnitContext*> removeList;
		for (const auto& [_, unitCtx] : unitStateContexts_)
		{
			if (unitCtx.hp_ && unitCtx.hp_ <= 0)
			{
				removeList.emplace_back(&unitCtx);
			}
		}

		for (auto unitCtx : removeList)
		{	
			const auto unitId = unitCtx->unitId_;

			world_->TryRemoveUnit(*unitCtx);
			unitStateContexts_.erase(unitId);

			sw::io::UnitDied unitDiedEvent;
			unitDiedEvent.unitId = unitId;
			eventBuffer_.emplace_back(std::move(unitDiedEvent));
		}
	}

	void Simulation::EmitEvents() 
	{
		sw::EventLog eventLog;
		for (auto& eventData : eventBuffer_)
		{
			std::visit([&eventLog, tick = tickCounter_](auto&& data) 
				{ 					
					eventLog.log(tick, data);
				}, eventData);
		}		
	}

	void Simulation::CreateWorld(const Size& newSize) 
	{
		if (!world_)
		{
			world_ = std::make_unique<World>(newSize);
			sw::io::MapCreated newEvent;
			newEvent.width = newSize.width_;
			newEvent.height = newSize.height_;
			eventBuffer_.emplace_back(std::move(newEvent));
		}
		else
		{
			assert(false && "[Info] World alredy created");
		}
	}

	bool Simulation::SpawnUnit(const UnitContext& unitContext) 
	{
		auto it = unitStateContexts_.find(unitContext.unitId_);
		if (it != unitStateContexts_.end())
		{
			assert(false && "[Info] unit already exist");
			return false;
		}

		assert(world_ && "[Warning] world is not created");
		if (world_ && world_->TryAddUnit(unitContext))
		{
			unitStateContexts_.insert(std::make_pair(unitContext.unitId_, unitContext));
			
			sw::io::UnitSpawned newEvent;
			newEvent.unitId = unitContext.unitId_;
			newEvent.unitType = unitContext.unitType_;
			const auto& position = unitContext.position_;
			newEvent.x = position.x_;
			newEvent.y = position.y_;
			eventBuffer_.emplace_back(std::move(newEvent));

			return true;
		}

		return false;
	}

	void Simulation::SetMoveDestination(const UnitId unitId, const Position& destination) 
	{
		auto unitIt = unitStateContexts_.find(unitId);
		if (unitIt == unitStateContexts_.end())
		{
			assert(false && "[Warning] Unit is not in index");
			return;
		}

		auto& [_, unitCtx] = *unitIt;
		unitCtx.destinationPosition_ = destination;

		sw::io::MarchStarted newEvent;
		newEvent.unitId = unitId;
		newEvent.x = unitCtx.position_.x_;
		newEvent.y = unitCtx.position_.y_;
		newEvent.targetX = destination.x_;
		newEvent.targetY = destination.y_;
		eventBuffer_.emplace_back(std::move(newEvent));
	}

	Position Simulation::GetUnitPosition(UnitId unitId)
	{		
		if (world_)
		{
			return world_->GetUnitPosition(unitId);
		}

		return Position(0, 0);
	}

	std::vector<UnitId> Simulation::GetEnemiesInRange(UnitId requesterId, uint32_t minRange, uint32_t maxRange) const
	{
		std::vector<UnitId> result;

		assert(world_ && "world is not created");
		if (!world_)
		{
			return result;
		}

		auto requesterIt = unitStateContexts_.find(requesterId);
		if (requesterIt == unitStateContexts_.end())
		{
			return result;
		}

		const auto& [_, requesterCtx] = *requesterIt;
		const auto& pos = requesterCtx.position_;

		uint32_t startX = (pos.x_ > maxRange) ? pos.x_ - maxRange : 0;
		uint32_t startY = (pos.y_ > maxRange) ? pos.y_ - maxRange : 0;
		uint32_t endX = std::min(pos.x_ + maxRange, world_->GetSize().width_ - 1);
		uint32_t endY = std::min(pos.y_ + maxRange, world_->GetSize().height_ - 1);

		for (uint32_t y = startY; y <= endY; ++y)
		{
			for (uint32_t x = startX; x <= endX; ++x)
			{
				uint32_t distance = std::abs((int)x - (int)pos.x_) + std::abs((int)y - (int)pos.y_);

				if (distance < minRange || distance > maxRange)
				{
					continue;
				}

				for (UnitId id : world_->GetUnitsAt(x, y))
				{
					auto candidateIt = unitStateContexts_.find(id);
					if (candidateIt == unitStateContexts_.end())
					{
						continue;
					}		

					result.emplace_back(id);
				}
			}
		}

		return result;
	}
}
