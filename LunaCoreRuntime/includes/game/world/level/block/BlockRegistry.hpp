#pragma once

#include <utility>
#include <string>
#include "game/types.h"
#include "game/asserts.h"
#include "game/cgmalloc.hpp"
#include "game/gstd/gstd_string.hpp"
#include "game/world/item/Item.hpp"
#include "game/world/item/BlockItem.hpp"
#include "game/world/level/material/Material.hpp"
#include "game/world/level/block/Block.hpp"
#include "game/world/level/block/StoneBlock.hpp"
#include "game/world/level/block/BushBlock.hpp"
#include "game/world/level/block/FlowerBlock.hpp"
#include "game/world/level/block/CropsBlock.hpp"
#include "game/world/level/block/GlassBlock.hpp"
#include "game/world/level/block/OreBlock.hpp"
#include "game/world/level/block/HeavyBlock.hpp"

namespace Minecraft {
    class BlockRegistry {
    public:
        // Returns true if block ID is in valid range (0..255) and not yet taken
        static bool isIdAvailable(u8 id) {
            if (Block::mBlocks[id] != nullptr) return false;
            if (Item::mItems[id] != nullptr) return false;
            return true;
        }

        static Block* getBlock(u8 id) {
            return Block::mBlocks[id];
        }

        // Generic block registration template
        template <typename T, typename... Args>
        static T* registerBlock(const char* name, u8 id, Block::RenderLayer layer, const char* namesp = nullptr, Args&&... args) {
            if (!isIdAvailable(id)) {
                return nullptr;
            }

            T* block = static_cast<T*>(gstd::malloc(sizeof(T)));
            if (!block) return nullptr;

            new (block) T(gstd::string(name), id, std::forward<Args>(args)...);

            if (namesp && namesp[0] != '\0') {
                std::string desc = "tile." + std::string(namesp) + "." + std::string(name);
                block->descriptionId.set(desc.c_str());
            }

            // Register in global array
            Block::mBlocks[id] = block;
            block->setRenderLayer(layer);

            // Create and register corresponding BlockItem for inventory support
            BlockItem* item = static_cast<BlockItem*>(gstd::malloc(sizeof(BlockItem)));
            if (item) {
                new (item) BlockItem(gstd::string(name), static_cast<short>(id - 256));
                if (namesp && namesp[0] != '\0') {
                    std::string itemDesc = "tile." + std::string(namesp) + "." + std::string(name);
                    item->descriptionId.set(itemDesc.c_str());
                }
                Item::mItems[id] = item;
            }

            return block;
        }

        // Convenience methods for specific block archetypes
        static Block* registerSolidBlock(const char* name, u8 id, const char* namesp = nullptr, const Material* material = nullptr) {
            if (!material) material = Material::get(Material::Type::Stone);
            return registerBlock<Block>(name, id, Block::RenderLayer::Solid, namesp, material);
        }

        static StoneBlock* registerStoneBlock(const char* name, u8 id, const char* namesp = nullptr) {
            return registerBlock<StoneBlock>(name, id, Block::RenderLayer::Solid, namesp);
        }

        static FlowerBlock* registerFlowerBlock(const char* name, u8 id, const char* namesp = nullptr, u32 flowerType = 0) {
            return registerBlock<FlowerBlock>(name, id, Block::RenderLayer::AlphaTest, namesp, flowerType);
        }

        static CropsBlock* registerCropsBlock(const char* name, u8 id, const char* namesp = nullptr) {
            return registerBlock<CropsBlock>(name, id, Block::RenderLayer::Crops, namesp);
        }

        static GlassBlock* registerGlassBlock(const char* name, u8 id, const char* namesp = nullptr, bool translucent = false) {
            Block::RenderLayer layer = translucent ? Block::RenderLayer::Translucent : Block::RenderLayer::AlphaTest;
            return registerBlock<GlassBlock>(name, id, layer, namesp, nullptr, false);
        }

        static OreBlock* registerOreBlock(const char* name, u8 id, const char* namesp = nullptr) {
            return registerBlock<OreBlock>(name, id, Block::RenderLayer::Solid, namesp);
        }

        static SandBlock* registerSandBlock(const char* name, u8 id, const char* namesp = nullptr) {
            return registerBlock<SandBlock>(name, id, Block::RenderLayer::Solid, namesp);
        }

        static HeavyBlock* registerHeavyBlock(const char* name, u8 id, const char* namesp = nullptr, const Material* material = nullptr) {
            return registerBlock<HeavyBlock>(name, id, Block::RenderLayer::Solid, namesp, material);
        }
    };
}
