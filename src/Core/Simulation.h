#pragma once

#include "Core/Common.h"
#include "Core/UnitContext.h"
#include "Core/World.h"
#include "Core/IUnitBehaviour.h"

#include "IO/System/TypeRegistry.hpp"

#include "IO/Commands/CreateMap.hpp"
#include "IO/Commands/SpawnSwordsman.hpp"
#include "IO/Commands/SpawnHunter.hpp"
#include "IO/Commands/March.hpp"

#include "IO/Events/MapCreated.hpp"
#include "IO/Events/UnitSpawned.hpp"
#include "IO/Events/MarchStarted.hpp"
#include "IO/Events/MarchEnded.hpp"
#include "IO/Events/UnitMoved.hpp"
#include "IO/Events/UnitAttacked.hpp"
#include "IO/Events/UnitDied.hpp"

#include <variant>
#include <vector>
#include <memory>
#include <optional>
#include <unordered_map>

namespace Core
{
	using CommandData	= std::variant<sw::io::CreateMap, sw::io::SpawnSwordsman, sw::io::SpawnHunter, sw::io::March>;
	using EventData		= std::variant<
		sw::io::MapCreated, sw::io::UnitSpawned, 
		sw::io::MarchStarted, sw::io::MarchEnded, sw::io::UnitMoved,
		sw::io::UnitAttacked, sw::io::UnitDied
	>;	

	using CommandDispatcher = sw::TypeRegistry;
	using UnitBehaviourRegistry = sw::TypeRegistry;	

	/*
		*	Контекст намерения 
	*/
	struct Intent
	{
		enum class IntentType : int
		{
			UNKNOWN, Move, Fight
		};

		IntentType type_ = IntentType::UNKNOWN;

		UnitId unitId_;
		std::optional<Position> destinationPoint_;
		std::optional<UnitId> attackTarget_;
		std::optional<uint32_t> damage_;

		Intent(UnitId unitId, IntentType type) :
				unitId_(unitId),
				type_(type)
			{}
	};

	class Simulation;
	/*
		*	Интерфейс обработчика комманд симуляции 
	*/
	template <typename CommandT>
	class ICommandHandler
	{
	public:
		virtual ~ICommandHandler() = default;
		virtual void Apply(Simulation&, const CommandT&) = 0;
	};

	/*
		*	Центральный оркестратор симуляции.
		*
		*	Responsibilities:
		* - хранение состояния мира и юнитов
		* - выполнение фаз симуляции
		* - применение сценарных команд
		* - генерация событий
		*
		*	Invariants:
		* - одновременно существует только один World
		* - unitId уникален
		* - world и unitStateContexts согласованы
	*/
	/*
		Simulation pipeline:

		1. ApplyScenarioCommands
		2. EvaluateMovementIntents
		3. ResolveMovement
		4. EvaluateCombatIntents
		5. ResolveCombat
		6. Cleanup
		7. EmitEvents
	*/
	class Simulation : public std::enable_shared_from_this<Simulation>
	{
	public:		
		/*
			*	Загружает сценарий
			*	Запускает цикл симуляции
		*/
		void Run();

		/*
			*	Добавляет комманду в сценарий симуляции
		*/
		void AddCommand(const CommandData& command)
		{
			scenarioCommands_.emplace_back(command);
		}	

		template <typename TCmdHandler, typename... Interfaces>
		void RegisterCmdHandler()
		{
			commandDispatcher_.template emplace<TCmdHandler, Interfaces...>();
		}

		template <typename TUnitBehaviour, typename... Interfaces>
		void RegisterUnitBehaviour()
		{
			unitBehaviourRegistry_.template emplace<TUnitBehaviour, Interfaces...>();
		}

		template <typename T>
		std::shared_ptr<T> GetUnitBehaviour()
		{
			return unitBehaviourRegistry_.get<T>();			
		}

		/*
			*	Только один мир одновременно в рамках одной симуляции
		*/
		void CreateWorld(const Size& newSize);
		/*\
			*	Спавнит только новый юнит 
			*	Добавляет юнита в spatial индексатор
		*/
		bool SpawnUnit(const UnitContext&);
		void SetMoveDestination(const UnitId, const Position& destination);
		Position GetUnitPosition(UnitId);

		std::vector<UnitId> GetEnemiesInRange(UnitId requester, uint32_t minRange, uint32_t maxRange) const;

	private:
		/*
			*	Команды ввода применяются 
		*/
		void ApplyScenarioCommands();
		/*
			*	[UnitBehaviour] рассчитывает намерение юнита перемещаться  
		*/
		void EvaluateMovementIntents(std::vector<Intent>& intentsBuffer);
		/*
			*	Рассчитывает и валидирует перемещение юнитов и обновляет spatial индекс.
			*	Буффер содержит только намерения о перемещении
		*/
		void ResolveMovement(std::vector<Intent>& intentsBuffer);
		/*
			*	[UnitBehaviour] рассчитывает намерение юнита биться
		*/
		void EvaluateCombatIntents(std::vector<Intent>& intentsBuffer);
		/*			
			*	Рассчет и валидация битв
			*	Буффер содержит только намерения битвы
			*	Цель атаки существует
		*/
		void ResolveCombat(std::vector<Intent>& intentsBuffer);
		/*
			*	Убирает из мира всех юнитов с 0хп
			*	Удаляет мервых юнитов из spatial индекса
		*/
		void Cleanup();
		void EmitEvents();

		bool ShouldContinue() const;

	private:
		CommandDispatcher commandDispatcher_;
		UnitBehaviourRegistry unitBehaviourRegistry_;

		std::vector<CommandData> scenarioCommands_;
		std::vector<EventData> eventBuffer_;

		std::unordered_map<UnitId, UnitContext> unitStateContexts_;
		std::unique_ptr<World> world_ = nullptr;
		
		uint64_t tickCounter_;
	};
}