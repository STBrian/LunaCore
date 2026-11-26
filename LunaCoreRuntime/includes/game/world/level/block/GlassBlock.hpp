#pragma once

#include "game/asserts.h"
#include "game/gstd/gstd_string.hpp"
#include "game/world/level/block/Block.hpp"

namespace Minecraft {
    class GlassBlock : public Block {
    public:
        constexpr static u16 SIZEOF = 0x278;
        inline static void* VTABLE = reinterpret_cast<void*>(0x00996598);

        u32 fancyFlag; // 0x274

        GlassBlock(const gstd::string& nameId, int id, const Material* material = nullptr, bool fancy = false)
            : Block(nameId, id, material ? material : Material::get(Material::Type::Glass)), fancyFlag(fancy ? 1 : 0) {
            *(void**)this = VTABLE;
            setSoundType(SoundType::Glass);
            setLightBlock(0);
            setSolid(false);
            setRenderLayer(RenderLayer::AlphaTest);
        }
    };

    ASSERT_SIZE(GlassBlock, GlassBlock::SIZEOF);
}
