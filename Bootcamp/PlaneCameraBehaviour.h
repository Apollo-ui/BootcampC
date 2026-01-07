//◦ Playrix ◦
#pragma once

#include <Visual/Behaviour/Behaviour.h>

namespace GameProject::CoreGame
{
    /// @category(Bootcamp) @name(PlaneCamera)
    class PlaneCameraBehaviour : public Visual::Behaviour
    {
        VISUAL_CLASS()
    protected:
        void Update(float) override;

    private:
        /// @property @tooltip(Ссылка на объект, за которым будет следить камера)
        Visual::NodeRef _target;
        /// @property @tooltip(Максимальное допустимое расстояние камеры от цели по оси X)
        float _maxCameraDistance {400};
    };
}