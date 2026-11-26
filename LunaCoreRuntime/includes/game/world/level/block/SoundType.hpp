#pragma once

#include "game/types.h"
#include "game/gstd/gstd_string.hpp"

namespace Minecraft {
    struct SoundType {
        enum Id : u8 {
            Wood = 1,
            Gravel = 2,
            Stone = 3,
            Metal = 4,
            Grass = 6,
            Sand = 7,
            Cloth = 8,
            Glass = 9,
            Snow = 10,
            Ladder = 11,
            Anvil = 12,
            Slime = 13,
            Silent = 14
        };

        static u8 getIdByName(const gstd::string& name) {
            return reinterpret_cast<u8(*)(const gstd::string&)>(0x00148B84)(name);
        }
    };
}
