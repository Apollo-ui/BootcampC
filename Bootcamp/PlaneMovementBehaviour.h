//◦ Playrix ◦
#pragma once

#include <Visual/Behaviour/Behaviour.h>

namespace GameProject::CoreGame
{
    /// @category(Bootcamp) @name(PlaneMovement)
    class PlaneMovementBehaviour : public Visual::Behaviour 
    {
        VISUAL_CLASS()
    public:
        using Ptr = Core::IntrusivePtr<PlaneMovementBehaviour>;

        void SetSpeedUp(bool isSpeedUp);
        void SetFreeze(bool isFreeze);
        void SetStop(bool isStop);
        
        Core::FPoint CalculateSpeed(float dt);

    protected:
        void Update(float dt) override;

    private:
        void UpdatePosition(float dt);

    private:
        /// @property @tooltip(Гравитация)
        Core::FPoint _gravity {0.0f, 0.0f};
        /// @property @tooltip(Ускорение при активном ускорителе)
        Core::FPoint _acceleration {0.0f, 0.0f};
        /// @property @readonly @tooltip(Текущее значение скорости) 
        Core::FPoint _speed {0.0f, 0.0f};                   
        /// @property @tooltip(Ограничение скорости по X)
        float _speedLimitX {3000.0f};
        /// @property  @tooltip(Активность ускорителя)
        bool _isSpeedUp {false};
        /// @property  @tooltip(Активность заморозки)
        bool _isFreeze {false};        
        /// @property  @tooltip(Флаг остановки самолета)
        bool _isStop {false};
    };
}