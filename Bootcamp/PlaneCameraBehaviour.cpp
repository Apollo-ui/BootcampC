//◦ Playrix ◦
#include "stdafx.h"
#include <Visual/Camera.h>

#include "PlaneCameraBehaviour.h"
#include <Codegen/PlaneCameraBehaviour.generated.hpp>

namespace GameProject::CoreGame
{
	void PlaneCameraBehaviour::Update(float)
    {
        auto&& planeRef = _target.Get();
        if (!planeRef) {
            return;
        }

        const Core::Vector3 planePos = planeRef.GetTransform().GetWorldPosition();

        Visual::Camera* const camRef = GetNode().GetDrawCamera();
        Core::Vector3 camPos = camRef->GetPosition();

        const float xPosDiff = planePos.x - camPos.x;
        if (xPosDiff > _maxCameraDistance) {
            camPos.x = planePos.x - _maxCameraDistance;
        } 
        else if (xPosDiff < -_maxCameraDistance) {
            camPos.x = planePos.x + _maxCameraDistance;
        }        

        camRef->SetPosition(camPos);
    }
}
