//◦ Playrix ◦
#include "stdafx.h"
#include <CoreGame/UI/Windows/CoreGameWinPopup.h>

#include "PlaneLandingBehaviour.h"
#include <Codegen/PlaneLandingBehaviour.generated.hpp>

namespace GameProject::CoreGame
{
    void PlaneLandingBehaviour::Update(float dt)
    {
        if (_isLanding) 
        {
            Landing(dt);
        }
        else if (CanStartLanding())
        {
            _isLanding = true;

            if (!_movement) {
                return;
            }
            _movement->SetStop(true);
            _speed = _movement->CalculateSpeed(dt);
            _speed.y = 0;
        }
    }

    void PlaneLandingBehaviour::OnEnabled() 
    {
        _movement = GetNode().GetBehaviour<PlaneMovementBehaviour>();
        Assert2(_movement, "Отсутсвует PlaneMovement");
    }
    
    void PlaneLandingBehaviour::Landing(float dt)
    {
        if (!_movement) {
            return;
        }
        Core::FPoint planePos = _movement->GetTransform().GetLocalPosition2D();
        _movement->GetTransform().SetLocalPosition2D(planePos + _speed * dt);

        float k = 1.0f - _slowdownRatio * dt;        
        k = std::max(0.0001f, k);
        _speed *= k;

        if (_speed.Length() < 0.001f) {
            _isLanding = false;
        }

        _stopThreshold = std::max(0.001f, _stopThreshold);
        if (_speed.Length() < _stopThreshold && !UI::CoreGameWinPopupWindow::Instance()->IsActive()) {
            UI::CoreGameWinPopupWindow::Instance()->Open();
        }
    }

    bool PlaneLandingBehaviour::CanStartLanding() const
    {
        if (!_movement) {
            return false;
        }
        Core::FPoint planePos = _movement->GetTransform().GetLocalPosition2D();
        return planePos.y <= _landingHeightLevel;
    }
}