//◦ Playrix ◦
#include "stdafx.h"
#include <CoreGame/Data/GameData.h>
#include <CoreGame/Data/FuelChangedMessage.h>
#include <Game/StateManager/GameStateManager.h>

#include "FuelBehaviour.h"
#include <Codegen/FuelBehaviour.generated.hpp>

namespace GameProject::CoreGame
{
    void FuelBehaviour::Collect()
    {
        if (auto data = Game::GameStateManager::FindValue<GameData>()) {
            if (data->fuelLevel < data->maxFuelLevel) 
            {
                data->fuelLevel += _fuelAmount;
                Core::Math::Clamp(data->fuelLevel, 1.0f, data->maxFuelLevel);
                Visual::GlobalBroadcaster<FuelChangedMessage>::SendEvent({});
            }            
        }
    }
}