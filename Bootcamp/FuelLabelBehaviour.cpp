//◦ Playrix ◦
#include "stdafx.h"
#include <CoreGame/Data/GameData.h>
#include <CoreGame/Data/FuelChangedMessage.h>
#include <Game/StateManager/GameStateManager.h>

#include "FuelLabelBehaviour.h"
#include <Codegen/FuelLabelBehaviour.generated.hpp>

namespace GameProject::CoreGame
{
    void FuelLabelBehaviour::UpdateLabel()
    {
        auto data = Game::GameStateManager::FindValue<GameData>();
        if (data && _label) {
            _label.Get()->SetText(fmt::format("{:.2f}", data->fuelLevel));  
        }
    }

    void FuelLabelBehaviour::OnEnabled()
    {
        Visual::GlobalBroadcaster<FuelChangedMessage>::Subscribe(_fuelChangedSubscription, [this](auto&&) {UpdateLabel();});
        UpdateLabel();       
    }
    
    void FuelLabelBehaviour::OnDisabled()
    {
        _fuelChangedSubscription.RemoveAllSubscriptions();
    }
}