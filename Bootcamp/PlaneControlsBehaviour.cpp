//◦ Playrix ◦
#include "stdafx.h"
#include <CoreGame/Data/GameData.h>
#include <CoreGame/Data/FuelChangedMessage.h>
#include <Game/StateManager/GameStateManager.h>

#include "PlaneControlsBehaviour.h"
#include "PlaneInputHandler.h"
#include <Codegen/PlaneControlsBehaviour.generated.hpp>

namespace GameProject::CoreGame
{
    void PlaneControlsBehaviour::OnEnabled()
    {
        _inputHandler = Visual::New<PlaneInputHandler>(*this);
        _inputHandler->RegisterInputHandlerIfNeeded();

        _movement = GetNode().GetBehaviour<PlaneMovementBehaviour>();
        if(!_movement) {
            return;
        }
        _movement->SetFreeze(true);
    }
    
    void PlaneControlsBehaviour::Update(float dt)
    {
        if (!_inputHandler) {
            return;
        }        
        _inputHandler->OnHandlerDraw();

        auto data = Game::GameStateManager::FindValue<GameData>();
        if (_isPressed && data) {
            data->fuelLevel -= _fuelConsumption * dt;
            data->fuelLevel = std::max(0.0f, data->fuelLevel);
            Visual::GlobalBroadcaster<FuelChangedMessage>::SendEvent({});

            if (data->fuelLevel == 0.0f) {
                this->OnRelease();
            }
        }    
    }

    void PlaneControlsBehaviour::OnPress() 
    {       
        _isPressed = true;

        if (!_movement) {
            return;
        }        
        _movement->SetFreeze(false);
        _movement->SetSpeedUp(true);
    }

    void PlaneControlsBehaviour::OnRelease()
    {   
        _isPressed = false;
        
        if (!_movement) {
            return;
        }        
        _movement->SetSpeedUp(false);        
    }
}