//◦ Playrix ◦
#pragma once

#include "PlaneMovementBehaviour.h"
#include <Visual/Behaviour/Behaviour.h>

namespace GameProject::CoreGame
{
    /// @category(Bootcamp) @name(PlaneLanding)
    class PlaneLandingBehaviour : public Visual::Behaviour 
    {
        VISUAL_CLASS()
    protected:
        void Update(float) override;
        void OnEnabled() override;
        
    private:
        void Landing(float dt);
        bool CanStartLanding() const;

    private:    
        PlaneMovementBehaviour::Ptr _movement;
        Core::FPoint _speed;
        
        /// @property @tooltip(Уровень высоты, при достижении которого начинается посадка)
        float _landingHeightLevel {0.0f};
         /// @property @tooltip(Значение горизонтальной скорости для вызова окна результатов)
        float _stopThreshold {0.0f};
        /// @property @range(0.1f, 1.0f) @tooltip(Коэффициент замедления при посадке. Может быть от 0.1 до 1.0)
        float _slowdownRatio {0.15f};
        /// @property @tooltip(Флаг, показывающий, началась ли посадка)
        bool _isLanding {false};
    };
}