#pragma once

#include "game/asserts.h"
#include "game/gstd/gstd_string.hpp"
#include "game/world/level/block/BushBlock.hpp"

namespace Minecraft {
    class CropsBlock : public BushBlock {
    public:
        constexpr static u16 SIZEOF = 0x274;
        inline static void* VTABLE = reinterpret_cast<void*>(0x009D35E0);

        CropsBlock(const gstd::string& nameId, int id)
            : BushBlock(nameId, id) {
            *(void**)this = VTABLE;
            setPushesOutItems(true);
            setDestroyTime(0.0f);
            setSoundType(SoundType::Grass);
            setRenderLayer(RenderLayer::Crops);
        }
    };

    ASSERT_SIZE(CropsBlock, CropsBlock::SIZEOF);
}
