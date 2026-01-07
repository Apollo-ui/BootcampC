//◦ Playrix ◦
#pragma once

#include "PlaneMovementBehaviour.h"
#include <Visual/Behaviour/Behaviour.h>

namespace GameProject::CoreGame
{
    class PlaneInputHandler;
    
    /// @category(Bootcamp) @name(PlaneControls)
    class PlaneControlsBehaviour : public Visual::Behaviour 
    {
        VISUAL_CLASS()    
    public:
        void OnPress();
        void OnRelease(); 

    protected:
        void OnEnabled() override;
        void Update(float dt) override;  

    private:        
        Core::IntrusivePtr<PlaneInputHandler> _inputHandler;
        PlaneMovementBehaviour::Ptr _movement;
        
        /// @property @tooltip(Потребление топлива)
        float _fuelConsumption {5.0f};
        /// @property @readonly
        bool _isPressed {false};
    };
}