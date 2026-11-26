#pragma once

#include "game/asserts.h"
#include "game/gstd/gstd_string.hpp"
#include "game/world/level/block/Block.hpp"

namespace Minecraft {
    class HeavyBlock : public Block {
    public:
        constexpr static u16 SIZEOF = 0x274;
        inline static void* VTABLE = reinterpret_cast<void*>(0x0099B694);

        HeavyBlock(const gstd::string& nameId, int id, const Material* material = nullptr)
            : Block(nameId, id, material ? material : Material::get(Material::Type::Sand)) {
            *(void**)this = VTABLE;
            hasGravity = 1;
            isHeavy = 1;
            setSoundType(SoundType::Gravel);
            setRenderLayer(RenderLayer::Solid);
        }
    };

    ASSERT_SIZE(HeavyBlock, HeavyBlock::SIZEOF);

    class SandBlock : public HeavyBlock {
    public:
        inline static void* VTABLE = reinterpret_cast<void*>(0x009969F4);

        SandBlock(const gstd::string& nameId, int id)
            : HeavyBlock(nameId, id, Material::get(Material::Type::Sand)) {
            *(void**)this = VTABLE;
            setSoundType(SoundType::Sand);
            setDestroyTime(0.5f);
            setExplodeable(2.5f);
        }
    };

    ASSERT_SIZE(SandBlock, HeavyBlock::SIZEOF);
}
