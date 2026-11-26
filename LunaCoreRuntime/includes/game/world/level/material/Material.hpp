#pragma once

#include "game/types.h"

namespace Minecraft {
    class Material {
    public:
        enum class Type : int {
            Air = 0,
            Dirt = 1,
            Wood = 2,
            Stone = 3,
            Metal = 4,
            Water = 5,
            Lava = 6,
            Leaves = 7,
            Plant = 8,
            ReplaceablePlant = 9,
            Sponge = 10,
            Cloth = 11,
            Fire = 12,
            Sand = 14,
            Decorations = 15,
            Glass = 16,
            Explosive = 17,
            Coral = 18,
            Ice = 19,
            TopSnow = 20,
            Snow = 21,
            Cactus = 22,
            Clay = 23,
            Vegetable = 24,
            Portal = 25,
            Cake = 26,
            Web = 27,
            RedstoneWire = 28,
            Carpet = 29,
            Slime = 32
        };

        static Material* getMaterial(int id) {
            return reinterpret_cast<Material*(*)(int)>(0x00658DE8)(id);
        }

        static Material* get(Type type) {
            return getMaterial(static_cast<int>(type));
        }
    };
}
