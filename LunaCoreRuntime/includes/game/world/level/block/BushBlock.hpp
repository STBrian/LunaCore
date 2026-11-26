#pragma once

#include "game/asserts.h"
#include "game/gstd/gstd_string.hpp"
#include "game/world/level/block/Block.hpp"

namespace Minecraft {
    class BushBlock : public Block {
    public:
        constexpr static u16 SIZEOF = 0x274;
        inline static void* VTABLE = reinterpret_cast<void*>(0x009D2EB8);

        BushBlock(const gstd::string& nameId, int id, const Material* material = nullptr)
            : Block(nameId, id, material ? material : Material::get(Material::Type::Plant)) {
            *(void**)this = VTABLE;
            setPushesOutItems(true);
            setVisualShape(0.2f, 0.0f, 0.2f, 0.8f, 0.8f, 0.8f);
            setSolid(false);
            setDestroyTime(0.0f);
            setSoundType(SoundType::Grass);
            setRenderLayer(RenderLayer::AlphaTest);
        }
    };

    ASSERT_SIZE(BushBlock, BushBlock::SIZEOF);
}
