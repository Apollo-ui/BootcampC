//◦ Playrix ◦
#pragma once

#include <Visual/Behaviour/Behaviour.h>
#include <Visual/UI/Text/LabelComponent.h>

namespace GameProject::CoreGame
{
    /// @category(Bootcamp) @name(FuelLabel)
    class FuelLabelBehaviour : public Visual::Behaviour
    {
        VISUAL_CLASS()        
    public:
        using LabelRef = Visual::RefWrapper<Visual::UI::LabelComponent>;
        
        void UpdateLabel();

    protected:           
        void OnEnabled() override;
        void OnDisabled() override;

    private:    
        Visual::SignalSubscriptionHolderBase _fuelChangedSubscription;

        /// @property @tooltip(Ссылка на ноду с текстом)
        LabelRef _label;
    };
}