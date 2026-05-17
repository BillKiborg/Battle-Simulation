#pragma once

#include "Core/Common.h"
#include "Core/UnitContext.h"

#include <utility>
#include <vector>
#include <unordered_map>
#include <unordered_set>

namespace Core
{	
	/*
		 *	Содержит только живых юнитов
		 *
		 *	Инварианты:
		 * - units_ содержит только существующих юнитов
		 * - isOccupied отражает наличие юнита с occupiesCell_
	 */
	struct Cell
	{
		std::unordered_set<UnitId> units_;
		bool isOccupied = false;
	};

	/*
		 *	Индексирует юнитов симуляции
		 *
		 *	Инварианты:
		 * - каждый UnitId присутствует не более одного раза
		 * - каждый юнит принадлежит только одной Cell
		 * - unitPositionIndex_ и map_ всегда согласованы
		 * - все индексированные позиции находятся внутри World
		 * - Cell::isOccupied учитывает только юнитов с occupiesCell_
	*/
	class World
	{
	public: 
		World(const Size& size);

		/*
			*	Добавляет юнита в spatial index
			*	Каждый юнит индексируется только один раз			
			*	В клетке может быть только один юнит с occupiesCell
			*	Проверяет валидность добавления
			*	Проверяет границы
		*/
		bool TryAddUnit(const UnitContext&);

		/*
			*	Юнит занимает только одну клетку
		*/
		bool TryMoveUnit(const UnitContext& unitContext, const Position& newUnitPosition);

		/*
			*	Удаляет юнита из индекса 
		*/
		bool TryRemoveUnit(const UnitContext&);

		bool IsInside(uint32_t x, uint32_t y) const;

		Position GetUnitPosition(UnitId) const;

		Size GetSize() const
		{
			return size_;
		}

		std::unordered_set<UnitId> GetUnitsAt(uint32_t x, uint32_t y) const;

	private:
		const Size size_;
		std::vector<std::vector<Cell>> map_;
		std::unordered_map<UnitId, Position> unitPositionIndex_;
		
	};
}
