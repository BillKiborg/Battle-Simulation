#pragma once
#include "Core/IUnitBehaviour.h"

namespace Features
{
	/*
		*	{либо бьет}
		*	{либо стреляет}
		*	{либо перемещается}
		*	{либо бездействует}
		* 
		*	<Есть ли кто то рядом> -> Бъет
		*	<Есть ли кто то в диапозоне> -> Стреляет
		*	<Есть ли цель перемещения> -> Перемещается
	*/
	class HunterUnitBehaviour : public Core::IUnitBehaviour
	{
	public:
		/*
			*	Все необходимые охотнику поля присутвуют в контексте и валидные 
		*/
		void EvaluateMovement(
			Core::Simulation&, const Core::UnitContext&, std::vector<Core::Intent>& intentsBuffer) override;
		void EvaluateCombat(
			Core::Simulation&, const Core::UnitContext&, std::vector<Core::Intent>& intentsBuffer) override;
	};
}