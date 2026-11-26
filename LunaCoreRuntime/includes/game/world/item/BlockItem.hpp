#pragma once

#include "game/asserts.h"
#include "game/gstd/gstd_string.hpp"
#include "game/world/item/Item.hpp"

namespace Minecraft {
    class BlockItem : public Item {
    public:
        constexpr static u16 SIZEOF = 0xb0;
        inline static void* VTABLE = reinterpret_cast<void*>(0x009B22A0);

        u32 blockIdStored; // 0xac

        BlockItem(const gstd::string& nameId, short blockItemId)
            : Item(nameId, blockItemId), blockIdStored(static_cast<u32>(blockItemId + 256)) {
            *(void**)this = VTABLE;
        }
    };

    ASSERT_SIZE(BlockItem, BlockItem::SIZEOF);
}
