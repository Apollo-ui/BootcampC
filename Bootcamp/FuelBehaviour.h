//◦ Playrix ◦
#pragma once

#include <CoreGame/Collectibles/CollectibleItem.h>

namespace GameProject::CoreGame
{
    /// @category(Bootcamp) @name(Fuel)
    class FuelBehaviour : public CoreGame::CollectibleItem
    {
        VISUAL_CLASS()
    public:
        void Collect() override;

    private:
        /// @property @tooltip(Количество топлива)
        float _fuelAmount {0.0f};
    };
}