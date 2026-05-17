#include "World.h"
#include <assert.h>

namespace Core
{
	World::World(const Size& size) :
			size_(size),
			map_(size.height_, std::vector<Cell>(size.width_))
	{		
	}

	bool World::TryAddUnit(const UnitContext& unitContext) 
	{
		if (unitPositionIndex_.count(unitContext.unitId_))
		{
			return false;
		}

		const Position& unitPosition = unitContext.position_;
		if (unitPosition.y_ < size_.height_ && unitPosition.x_ < size_.width_)
		{
			auto& cell = map_[unitPosition.y_][unitPosition.x_];
			if (cell.isOccupied && unitContext.occupiesCell_)
			{
				return false;
			}

			cell.units_.insert(unitContext.unitId_);	
			unitPositionIndex_.emplace(unitContext.unitId_, unitPosition);			
			cell.isOccupied = unitContext.occupiesCell_;

			return true;
		}

		return false;
	}

	bool World::TryMoveUnit(const UnitContext& unitContext, const Position& newUnitPosition)
	{
		auto indexIt = unitPositionIndex_.find(unitContext.unitId_);
		if (indexIt == unitPositionIndex_.end())
		{
			return false;
		}

		if (newUnitPosition.y_ < size_.height_ && newUnitPosition.x_ < size_.width_)
		{
			auto& targetCell = map_[newUnitPosition.y_][newUnitPosition.x_];
			if (targetCell.isOccupied && unitContext.occupiesCell_)
			{
				return false;
			}

			auto currentPosition = indexIt->second;
			auto& currentCell = map_[currentPosition.y_][currentPosition.x_];			

			auto it = currentCell.units_.find(unitContext.unitId_);
			if (it == currentCell.units_.end())
			{
				assert(false && "World index corrupted");
				return false;
			}

			currentCell.units_.erase(it);
			if (unitContext.occupiesCell_)
			{
				currentCell.isOccupied = false;
			}

			targetCell.units_.insert(unitContext.unitId_);
			if (unitContext.occupiesCell_)
			{
				targetCell.isOccupied = true;
			}
			
			unitPositionIndex_.at(unitContext.unitId_) = newUnitPosition;
			return true;

		}

		return false;
	}

	bool World::TryRemoveUnit(const UnitContext& unitCtx)
	{		
		const auto& unitId = unitCtx.unitId_;
		if (auto it = unitPositionIndex_.find(unitId); it != unitPositionIndex_.end())
		{			
			const auto [_, unitPosition] = *it;
			auto& cell = map_[unitPosition.y_][unitPosition.x_];
			if (cell.units_.count(unitId))
			{				
				unitPositionIndex_.erase(it);
				cell.units_.erase(unitId);
				cell.isOccupied = unitCtx.occupiesCell_ ? false : cell.isOccupied;
				return true;
			}			
		}

		assert(false && "unit position is not in index");
		return false;
	}

	bool World::IsInside(uint32_t x, uint32_t y) const
	{
		return x < size_.width_ && y < size_.height_;		
	}

	Position World::GetUnitPosition(UnitId unitId) const
	{
		auto unitIt = unitPositionIndex_.find(unitId);
		if (unitIt != unitPositionIndex_.end())
		{
			auto [_, unitPos] = *unitIt;
			return unitPos;
		}

		assert(false && "[Warning] spatial index is corrupted");
		return Position(0, 0);
	}

	std::unordered_set<UnitId> World::GetUnitsAt(uint32_t x, uint32_t y) const
	{
		if (!IsInside(x, y))
		{
			return {};
		}		

		return map_[y][x].units_;
	}
}



