#pragma once
#include "Core/Common.h"
#include <optional>
#include <memory>
#include <string_view>

namespace Core
{
	using UnitTypeId = std::string_view;
	namespace UnitComponent
	{		
		using HP = uint32_t;
		using Strength = uint32_t;
		using Agility = uint32_t;
		using Range = uint32_t;
	}

	class IUnitBehaviour;

/*
	 *	Контекст состояния юнита
	 *
	 *	Инварианты:
	 * - unitId_ уникален в рамках Simulation
	 * - position_ всегда находится в границах World
	 * - behaviour_ должен быть установлен для активного юнита
	 * - hp_ == 0 означает, что юнит будет удалён на фазе Cleanup
	 * - destinationPosition_ == nullopt если юнит никуда не движется
	 * - occupiesCell_ участвует в проверке занятости позиции
 */
	struct UnitContext
	{
		UnitId unitId_;
		UnitTypeId unitType_;
		Position position_;
		bool occupiesCell_ = true;

		std::shared_ptr<IUnitBehaviour> behaviour_ = nullptr;

		std::optional<UnitComponent::HP> hp_;
		std::optional<UnitComponent::Strength> strength_;
		std::optional<UnitComponent::Agility> agility_;
		std::optional<UnitComponent::Range> range_;

		std::optional<Position> destinationPosition_;
		
		UnitContext(UnitId unitId, UnitTypeId unitType, const Position& position) :
				unitId_(unitId),
				unitType_(unitType),
				position_(position)
		{}
	};
}