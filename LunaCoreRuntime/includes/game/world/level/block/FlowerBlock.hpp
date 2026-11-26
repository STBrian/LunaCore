#pragma once

#include "game/asserts.h"
#include "game/gstd/gstd_string.hpp"
#include "game/world/level/block/BushBlock.hpp"

namespace Minecraft {
    class FlowerBlock : public BushBlock {
    public:
        constexpr static u16 SIZEOF = 0x278;
        inline static void* VTABLE = reinterpret_cast<void*>(0x0099B438);

        u32 flowerType; // 0x274

        FlowerBlock(const gstd::string& nameId, int id, u32 type = 0)
            : BushBlock(nameId, id), flowerType(type) {
            *(void**)this = VTABLE;
            setSoundType(SoundType::Grass);
            setRenderLayer(RenderLayer::AlphaTest);
        }
    };

    ASSERT_SIZE(FlowerBlock, FlowerBlock::SIZEOF);
}
