Архитектура:

Core
Simulation — управляет жизненным циклом тика:
EvaluateMovement
ResolveMovement
EvaluateCombat
ResolveCombat
Cleanup
EmitEvents

World — пространственный индекс карты:
хранит клетки
индекс UnitId -> Position
обеспечивает консистентность между индексом и картой

UnitContext
состояние юнита
характеристики
позиция
ссылка на поведение
цели движения

Intent
временное намерение юнита на текущую фазу
создаётся поведением
исполняется Resolve-фазой

Features
Unit behaviours:
SwordsmanUnitBehaviour
HunterUnitBehaviour
Command handlers