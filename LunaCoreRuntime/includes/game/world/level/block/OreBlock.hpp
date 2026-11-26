#pragma once

#include "game/asserts.h"
#include "game/gstd/gstd_string.hpp"
#include "game/world/level/block/Block.hpp"

namespace Minecraft {
    class OreBlock : public Block {
    public:
        constexpr static u16 SIZEOF = 0x274;
        inline static void* VTABLE = reinterpret_cast<void*>(0x009D128C);

        OreBlock(const gstd::string& nameId, int id)
            : Block(nameId, id, Material::get(Material::Type::Stone)) {
            *(void**)this = VTABLE;
            setSoundType(SoundType::Stone);
            setRenderLayer(RenderLayer::Solid);
            setDestroyTime(3.0f);
            setExplodeable(15.0f);
        }
    };

    ASSERT_SIZE(OreBlock, OreBlock::SIZEOF);
}
