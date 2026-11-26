#pragma once

#include "game/asserts.h"
#include "game/gstd/gstd_string.hpp"
#include "game/world/level/block/Block.hpp"

namespace Minecraft {
    class StoneBlock : public Block {
    public:
        constexpr static u16 SIZEOF = 0x274;
        inline static void* VTABLE = reinterpret_cast<void*>(0x009987DC);

        StoneBlock(const gstd::string& nameId, int id)
            : Block(nameId, id, Material::get(Material::Type::Stone)) {
            *(void**)this = VTABLE;
        }
    };

    ASSERT_SIZE(StoneBlock, StoneBlock::SIZEOF);
}
