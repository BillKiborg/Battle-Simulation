#include "Core/Simulation.h"
#include "Core/IUnitBehaviour.h"

#include "Features/CommandHandlers/CreateMapCmdHandler.h"
#include "Features/CommandHandlers/SpawnSwordsmanCmdHandler.h"
#include "Features/CommandHandlers/SpawnHunterCmdHandler.h"
#include "Features/CommandHandlers/MoveUnitCmdHandler.h"

#include "Features/Behaviours/SwordsmanUnitBehaviour.h"
#include "Features/Behaviours/HunterUnitBehaviour.h"

#include "IO/System/TypeRegistry.hpp"

#include <IO/Commands/CreateMap.hpp>
#include <IO/Commands/March.hpp>
#include <IO/Commands/SpawnHunter.hpp>
#include <IO/Commands/SpawnSwordsman.hpp>

#include <IO/Events/MapCreated.hpp>
#include <IO/Events/MarchEnded.hpp>
#include <IO/Events/MarchStarted.hpp>
#include <IO/Events/UnitAttacked.hpp>
#include <IO/Events/UnitDied.hpp>
#include <IO/Events/UnitMoved.hpp>
#include <IO/Events/UnitSpawned.hpp>
#include <IO/System/CommandParser.hpp>
#include <IO/System/EventLog.hpp>
#include <IO/System/PrintDebug.hpp>

#include <fstream>
#include <iostream>
#include <memory>

int main(int argc, char** argv)
{
	using namespace sw;

	if (argc != 2)
	{
		throw std::runtime_error("Error: No file specified in command line argument");
	}

	std::ifstream file(argv[1]);
	if (!file) try
	{
		throw std::runtime_error("Error: File not found - " + std::string(argv[1]));
	}
	catch (const std::runtime_error& exc)
	{
		std::cout << "Exc: " << exc.what() << "\n";
		return -1;
	}

	auto simulation = std::make_shared<Core::Simulation>();	
	auto addCommand = [&simulation](auto command)
	{
		printDebug(std::cout, command);
		simulation->AddCommand(command);
	};

	std::cout << "Commands:\n";
	io::CommandParser parser;
	parser.add<io::CreateMap>(addCommand)
		.add<io::SpawnSwordsman>(addCommand)
		.add<io::SpawnHunter>(addCommand)
		.add<io::March>(addCommand);

	parser.parse(file);

	simulation->RegisterCmdHandler<Features::CreateMapCmdHandler, Core::ICommandHandler<sw::io::CreateMap>>();
	simulation->RegisterCmdHandler<Features::SpawnSwordsmanCmdHandler, Core::ICommandHandler<sw::io::SpawnSwordsman>>();
	simulation->RegisterCmdHandler<Features::MoveUnitCmdHandler, Core::ICommandHandler<sw::io::March>>();
	simulation->RegisterCmdHandler<Features::SpawnHunterCmdHandler, Core::ICommandHandler<sw::io::SpawnHunter>>();

	simulation->RegisterUnitBehaviour<Features::SwordsmanUnitBehaviour, Core::IUnitBehaviour>();
	simulation->RegisterUnitBehaviour<Features::HunterUnitBehaviour, Core::IUnitBehaviour>();
	
	simulation->Run();

	return 0;
}
