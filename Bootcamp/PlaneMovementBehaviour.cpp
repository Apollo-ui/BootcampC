//◦ Playrix ◦
#include "stdafx.h"
#include <CoreGame/Data/GameData.h>
#include <Game/StateManager/GameStateManager.h>

#include "PlaneMovementBehaviour.h"
#include <Codegen/PlaneMovementBehaviour.generated.hpp>

namespace GameProject::CoreGame
{
    void PlaneMovementBehaviour::SetSpeedUp(bool isSpeedUp) {
        this->_isSpeedUp = isSpeedUp;
    }

    void PlaneMovementBehaviour::SetFreeze(bool isFreeze) {
        this->_isFreeze = isFreeze;
    }

    void PlaneMovementBehaviour::SetStop(bool isStop) {
        this->_isStop = isStop;
    }

    void PlaneMovementBehaviour::Update(float dt)
    {
        if (_isFreeze || _isStop) {
            return;
        }

        _speed = CalculateSpeed(dt);
        UpdatePosition(dt);

        if (auto data = Game::GameStateManager::FindValue<GameData>()) {
            data->distance += _speed.x * dt;
        }
    }

    Core::FPoint PlaneMovementBehaviour::CalculateSpeed(float dt)
    {
        _speed += _gravity * dt;

        if (_isSpeedUp) {
            _speed += _acceleration * dt;
        }  

        _speed.x = std::min(_speed.x, _speedLimitX);
        return _speed;
    }

    void PlaneMovementBehaviour::UpdatePosition(float dt)
    {
        const Core::FPoint curr_position = GetTransform().GetLocalPosition2D();
        this->GetTransform().SetLocalPosition2D(curr_position + _speed * dt);
    }
}