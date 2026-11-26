#include "LuaModules.hpp"

#include <cstring>
#include <string>

#include "Core/Event.hpp"
#include "game/Minecraft.hpp"
#include "game/world/item/Item.hpp"
#include "game/world/item/ItemInstance.hpp"
#include "game/world/level/block/Block.hpp"
#include "game/world/level/block/BlockRegistry.hpp"
#include "game/world/level/block/SoundType.hpp"
#include "game/world/level/material/Material.hpp"

#include "Helpers/Allocation.hpp"
#include "Helpers/LuaObject.hpp"

using namespace Minecraft;

// ----------------------------------------------------------------------------

/* @doc:v2
@module Game.Blocks
@desc Block management and registration module
*/

/* @doc:v2
@class MCBlock
@desc Represents a registered Minecraft block definition
@field ID integer Unique block identifier (0-255)
@field NameID string Name identifier of the block
@field DescriptionID string Description / localization ID (e.g. tile.mod.block)
@field DestroyTime number Block hardness / mining time
@field ExplosionResistance number Resistance to explosions
@field RenderLayer integer Graphic render pass
@field IsSolid boolean Whether the block is physically solid
@field SoundType integer Sound type identifier
*/

// ----------------------------------------------------------------------------
// Argument Parsing Helper
// ----------------------------------------------------------------------------

struct BlockArgs {
    const char* namesp;
    const char* name;
    u8 id;
    int nextArg;
};

static BlockArgs parseBlockArgs(lua_State* L) {
    BlockArgs args = { nullptr, nullptr, 0, 3 };
    if (lua_isnumber(L, 2)) {
        // Signature: (name: string, id: integer, ...)
        args.namesp = nullptr;
        args.name = luaL_checkstring(L, 1);
        args.id = static_cast<u8>(luaL_checkinteger(L, 2));
        args.nextArg = 3;
    } else {
        // Signature: (namespace: string, name: string, id: integer, ...)
        args.namesp = luaL_checkstring(L, 1);
        args.name = luaL_checkstring(L, 2);
        args.id = static_cast<u8>(luaL_checkinteger(L, 3));
        args.nextArg = 4;
    }
    return args;
}

// ----------------------------------------------------------------------------
// MCBlock Methods
// ----------------------------------------------------------------------------

/* @doc:v2
@method MCBlock:setDestroyTime(hardness: number): MCBlock
@desc Sets mining destroy time (hardness) of the block
@param hardness number Mining time in seconds
@return MCBlock
*/
static int l_Block_setDestroyTime(lua_State* L) {
    Block* block = LuaObjectUtils::CheckObject<Block>(L, 1, "MCBlock").get();
    float hardness = static_cast<float>(luaL_checknumber(L, 2));
    if (block) {
        block->setDestroyTime(hardness);
    }
    lua_settop(L, 1);
    return 1;
}

/* @doc:v2
@method MCBlock:setExplodeable(resistance: number): MCBlock
@desc Sets blast explosion resistance of the block
@param resistance number Resistance value
@return MCBlock
*/
static int l_Block_setExplodeable(lua_State* L) {
    Block* block = LuaObjectUtils::CheckObject<Block>(L, 1, "MCBlock").get();
    float resistance = static_cast<float>(luaL_checknumber(L, 2));
    if (block) {
        block->setExplodeable(resistance);
    }
    lua_settop(L, 1);
    return 1;
}

/* @doc:v2
@method MCBlock:setLightEmission(emission: number): MCBlock
@desc Sets light emission level of the block (from 0.0 to 1.0, maps to 0-15)
@param emission number Light emission fraction between 0.0 and 1.0
@return MCBlock
*/
static int l_Block_setLightEmission(lua_State* L) {
    Block* block = LuaObjectUtils::CheckObject<Block>(L, 1, "MCBlock").get();
    float emission = static_cast<float>(luaL_checknumber(L, 2));
    if (block) {
        block->setLightEmission(emission);
    }
    lua_settop(L, 1);
    return 1;
}

/* @doc:v2
@method MCBlock:setLightBlock(opacity: integer): MCBlock
@desc Sets light attenuation/opacity of the block (0 = fully transparent, 255 = fully opaque)
@param opacity integer Light opacity
@return MCBlock
*/
static int l_Block_setLightBlock(lua_State* L) {
    Block* block = LuaObjectUtils::CheckObject<Block>(L, 1, "MCBlock").get();
    u8 opacity = static_cast<u8>(luaL_checkinteger(L, 2));
    if (block) {
        block->setLightBlock(opacity);
    }
    lua_settop(L, 1);
    return 1;
}

/* @doc:v2
@method MCBlock:setSolid(solid: boolean): MCBlock
@desc Sets whether the block is physically solid
@param solid boolean Solid flag
@return MCBlock
*/
static int l_Block_setSolid(lua_State* L) {
    Block* block = LuaObjectUtils::CheckObject<Block>(L, 1, "MCBlock").get();
    bool solid = lua_toboolean(L, 2);
    if (block) {
        block->setSolid(solid);
    }
    lua_settop(L, 1);
    return 1;
}

/* @doc:v2
@method MCBlock:setPushesOutItems(push: boolean): MCBlock
@desc Sets whether entities and items are pushed out of this block
@param push boolean Push flag
@return MCBlock
*/
static int l_Block_setPushesOutItems(lua_State* L) {
    Block* block = LuaObjectUtils::CheckObject<Block>(L, 1, "MCBlock").get();
    bool push = lua_toboolean(L, 2);
    if (block) {
        block->setPushesOutItems(push);
    }
    lua_settop(L, 1);
    return 1;
}

/* @doc:v2
@method MCBlock:setSoundType(soundTypeId: integer): MCBlock
@desc Sets the sound type played when walking on or breaking this block
@param soundTypeId integer Sound type ID from Game.Blocks.SoundTypes
@return MCBlock
*/
static int l_Block_setSoundType(lua_State* L) {
    Block* block = LuaObjectUtils::CheckObject<Block>(L, 1, "MCBlock").get();
    u8 st = static_cast<u8>(luaL_checkinteger(L, 2));
    if (block) {
        block->setSoundType(st);
    }
    lua_settop(L, 1);
    return 1;
}

/* @doc:v2
@method MCBlock:setRenderLayer(layer: integer): MCBlock
@desc Sets graphic render layer pass from Game.Blocks.RenderLayers
@param layer integer Render layer pass (e.g. Solid, AlphaTest, Translucent, Crops)
@return MCBlock
*/
static int l_Block_setRenderLayer(lua_State* L) {
    Block* block = LuaObjectUtils::CheckObject<Block>(L, 1, "MCBlock").get();
    u16 layer = static_cast<u16>(luaL_checkinteger(L, 2));
    if (block) {
        block->setRenderLayer(static_cast<Block::RenderLayer>(layer));
    }
    lua_settop(L, 1);
    return 1;
}

/* @doc:v2
@method MCBlock:setVisualShape(minX: number, minY: number, minZ: number, maxX: number, maxY: number, maxZ: number): MCBlock
@desc Sets bounding box dimensions for visual shape and collisions
@param minX number Minimum X coordinate (0.0 to 1.0)
@param minY number Minimum Y coordinate (0.0 to 1.0)
@param minZ number Minimum Z coordinate (0.0 to 1.0)
@param maxX number Maximum X coordinate (0.0 to 1.0)
@param maxY number Maximum Y coordinate (0.0 to 1.0)
@param maxZ number Maximum Z coordinate (0.0 to 1.0)
@return MCBlock
*/
static int l_Block_setVisualShape(lua_State* L) {
    Block* block = LuaObjectUtils::CheckObject<Block>(L, 1, "MCBlock").get();
    float minX = static_cast<float>(luaL_checknumber(L, 2));
    float minY = static_cast<float>(luaL_checknumber(L, 3));
    float minZ = static_cast<float>(luaL_checknumber(L, 4));
    float maxX = static_cast<float>(luaL_checknumber(L, 5));
    float maxY = static_cast<float>(luaL_checknumber(L, 6));
    float maxZ = static_cast<float>(luaL_checknumber(L, 7));
    if (block) {
        block->setVisualShape(minX, minY, minZ, maxX, maxY, maxZ);
    }
    lua_settop(L, 1);
    return 1;
}

/* @doc:v2
@method MCBlock:getItemInstance([count]: integer, [data]: integer): MCItemInstance?
@desc Creates an item instance corresponding to this block for use in inventory
@param count integer? Stack count (default: 1)
@param data integer? Data / metadata value (default: 0)
@return MCItemInstance?
*/
static int l_Block_getItemInstance(lua_State* L) {
    Block* block = LuaObjectUtils::CheckObject<Block>(L, 1, "MCBlock").get();
    if (!block) return 0;
    Item* item = Item::mItems[block->getId()];
    if (!item) {
        lua_pushnil(L);
        return 1;
    }
    u16 count = (lua_gettop(L) >= 2) ? static_cast<u16>(luaL_checkinteger(L, 2)) : 1;
    u16 data = (lua_gettop(L) >= 3) ? static_cast<u16>(luaL_checkinteger(L, 3)) : 0;
    ItemInstance* ins = Core::alloc<ItemInstance>(item, count, data);
    LuaObjectUtils::NewObject(L, "MCItemInstance", ins);
    return 1;
}

// ----------------------------------------------------------------------------
// Game.Blocks Module Functions
// ----------------------------------------------------------------------------

/* @doc:v2
@func Game.Blocks.findBlockByID(id: integer): MCBlock?
@desc Find a registered block by its numerical ID (0-255)
@param id integer Block ID
@return MCBlock?
*/
static int l_Blocks_findBlockByID(lua_State* L) {
    int id = luaL_checkinteger(L, 1);
    if (id < 0 || id > 255) {
        lua_pushnil(L);
        return 1;
    }
    Block* block = BlockRegistry::getBlock(static_cast<u8>(id));
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

/* @doc:v2
@func Game.Blocks.findBlockByName(name: string): MCBlock?
@desc Find a registered block by its description name (e.g. tile.stone)
@param name string Block name
@return MCBlock?
*/
static int l_Blocks_findBlockByName(lua_State* L) {
    const char* name = luaL_checkstring(L, 1);
    Block* block = Block::lookupByName(gstd::string(name));
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

/* @doc:v2
@func Game.Blocks.isIdAvailable(id: integer): boolean
@desc Check if a block ID is within valid range and not yet allocated
@param id integer Block ID (0-255)
@return boolean
*/
static int l_Blocks_isIdAvailable(lua_State* L) {
    int id = luaL_checkinteger(L, 1);
    if (id < 0 || id > 255) {
        lua_pushboolean(L, false);
        return 1;
    }
    lua_pushboolean(L, BlockRegistry::isIdAvailable(static_cast<u8>(id)));
    return 1;
}

/* @doc:v2
@func Game.Blocks.registerBlock(namespace: string, name: string, id: integer, [renderLayer]: integer, [materialId]: integer): MCBlock?
@desc Register a generic custom block into the game
@param namespace string Mod namespace (or omitted if using signature: name, id, ...)
@param name string Block name identifier
@param id integer Block numerical ID (0-255)
@param renderLayer integer? Render layer pass from Game.Blocks.RenderLayers
@param materialId integer? Material ID from Game.Blocks.Materials
@return MCBlock?
*/
static int l_Blocks_registerBlock(lua_State* L) {
    BlockArgs args = parseBlockArgs(L);
    u16 layer = (lua_gettop(L) >= args.nextArg) ? static_cast<u16>(luaL_checkinteger(L, args.nextArg)) : 0;
    int matId = (lua_gettop(L) >= args.nextArg + 1) ? luaL_checkinteger(L, args.nextArg + 1) : 3;

    Material* mat = Material::getMaterial(matId);
    Block* block = BlockRegistry::registerBlock<Block>(
        args.name, args.id, static_cast<Block::RenderLayer>(layer), args.namesp, mat
    );
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

/* @doc:v2
@func Game.Blocks.registerSolidBlock(namespace: string, name: string, id: integer, [materialId]: integer): MCBlock?
@desc Register a solid custom block
@param namespace string Mod namespace
@param name string Block name
@param id integer Block ID
@param materialId integer? Optional Material ID (default: Stone)
@return MCBlock?
*/
static int l_Blocks_registerSolidBlock(lua_State* L) {
    BlockArgs args = parseBlockArgs(L);
    int matId = (lua_gettop(L) >= args.nextArg) ? luaL_checkinteger(L, args.nextArg) : 3;
    Material* mat = Material::getMaterial(matId);
    Block* block = BlockRegistry::registerSolidBlock(args.name, args.id, args.namesp, mat);
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

/* @doc:v2
@func Game.Blocks.registerStoneBlock(namespace: string, name: string, id: integer): MCBlock?
@desc Register a stone-type solid block
@param namespace string Mod namespace
@param name string Block name
@param id integer Block ID
@return MCBlock?
*/
static int l_Blocks_registerStoneBlock(lua_State* L) {
    BlockArgs args = parseBlockArgs(L);
    StoneBlock* block = BlockRegistry::registerStoneBlock(args.name, args.id, args.namesp);
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

/* @doc:v2
@func Game.Blocks.registerFlowerBlock(namespace: string, name: string, id: integer, [flowerType]: integer): MCBlock?
@desc Register a flower/plant block with cutout render and plant properties
@param namespace string Mod namespace
@param name string Block name
@param id integer Block ID
@param flowerType integer? Flower subtype index
@return MCBlock?
*/
static int l_Blocks_registerFlowerBlock(lua_State* L) {
    BlockArgs args = parseBlockArgs(L);
    u32 flowerType = (lua_gettop(L) >= args.nextArg) ? static_cast<u32>(luaL_checkinteger(L, args.nextArg)) : 0;
    FlowerBlock* block = BlockRegistry::registerFlowerBlock(args.name, args.id, args.namesp, flowerType);
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

/* @doc:v2
@func Game.Blocks.registerCropsBlock(namespace: string, name: string, id: integer): MCBlock?
@desc Register an agricultural crop block
@param namespace string Mod namespace
@param name string Block name
@param id integer Block ID
@return MCBlock?
*/
static int l_Blocks_registerCropsBlock(lua_State* L) {
    BlockArgs args = parseBlockArgs(L);
    CropsBlock* block = BlockRegistry::registerCropsBlock(args.name, args.id, args.namesp);
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

/* @doc:v2
@func Game.Blocks.registerGlassBlock(namespace: string, name: string, id: integer, [translucent]: boolean): MCBlock?
@desc Register a glass/transparent block
@param namespace string Mod namespace
@param name string Block name
@param id integer Block ID
@param translucent boolean? True for translucent tinted glass, false for cutout alpha test
@return MCBlock?
*/
static int l_Blocks_registerGlassBlock(lua_State* L) {
    BlockArgs args = parseBlockArgs(L);
    bool translucent = (lua_gettop(L) >= args.nextArg) ? lua_toboolean(L, args.nextArg) : false;
    GlassBlock* block = BlockRegistry::registerGlassBlock(args.name, args.id, args.namesp, translucent);
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

/* @doc:v2
@func Game.Blocks.registerOreBlock(namespace: string, name: string, id: integer): MCBlock?
@desc Register a mineral ore block
@param namespace string Mod namespace
@param name string Block name
@param id integer Block ID
@return MCBlock?
*/
static int l_Blocks_registerOreBlock(lua_State* L) {
    BlockArgs args = parseBlockArgs(L);
    OreBlock* block = BlockRegistry::registerOreBlock(args.name, args.id, args.namesp);
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

/* @doc:v2
@func Game.Blocks.registerSandBlock(namespace: string, name: string, id: integer): MCBlock?
@desc Register a gravity-affected sand block
@param namespace string Mod namespace
@param name string Block name
@param id integer Block ID
@return MCBlock?
*/
static int l_Blocks_registerSandBlock(lua_State* L) {
    BlockArgs args = parseBlockArgs(L);
    SandBlock* block = BlockRegistry::registerSandBlock(args.name, args.id, args.namesp);
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

/* @doc:v2
@func Game.Blocks.registerHeavyBlock(namespace: string, name: string, id: integer, [materialId]: integer): MCBlock?
@desc Register a custom gravity-affected falling block (gravel, etc.)
@param namespace string Mod namespace
@param name string Block name
@param id integer Block ID
@param materialId integer? Optional Material ID (default: Sand)
@return MCBlock?
*/
static int l_Blocks_registerHeavyBlock(lua_State* L) {
    BlockArgs args = parseBlockArgs(L);
    int matId = (lua_gettop(L) >= args.nextArg) ? luaL_checkinteger(L, args.nextArg) : 14;
    Material* mat = Material::getMaterial(matId);
    HeavyBlock* block = BlockRegistry::registerHeavyBlock(args.name, args.id, args.namesp, mat);
    LuaObjectUtils::NewObjectCheck(L, "MCBlock", block);
    return 1;
}

// ----------------------------------------------------------------------------
// Module Registration Table
// ----------------------------------------------------------------------------

static const luaL_Reg blocks_functions[] = {
    {"findBlockByID", l_Blocks_findBlockByID},
    {"findBlockByName", l_Blocks_findBlockByName},
    {"isIdAvailable", l_Blocks_isIdAvailable},
    {"registerBlock", l_Blocks_registerBlock},
    {"registerSolidBlock", l_Blocks_registerSolidBlock},
    {"registerStoneBlock", l_Blocks_registerStoneBlock},
    {"registerFlowerBlock", l_Blocks_registerFlowerBlock},
    {"registerCropsBlock", l_Blocks_registerCropsBlock},
    {"registerGlassBlock", l_Blocks_registerGlassBlock},
    {"registerOreBlock", l_Blocks_registerOreBlock},
    {"registerSandBlock", l_Blocks_registerSandBlock},
    {"registerHeavyBlock", l_Blocks_registerHeavyBlock},
    {NULL, NULL}
};

// ----------------------------------------------------------------------------

bool Core::Module::RegisterBlocksModule(lua_State *L) {
    // Build MCBlock class
    ClassBuilder<Block>(L, "MCBlock")
        .property("ID", &Block::blockId, true)
        .property("DestroyTime", &Block::destroyTime)
        .property("ExplosionResistance", &Block::explosionResistance)
        .property("RenderLayer", &Block::renderLayer)
        .property("IsSolid", &Block::isSolid)
        .property("SoundType", &Block::soundType)
        .property_get<Block, const char*>("NameID", [](const Block& b) -> const char* {
            return b.name.c_str();
        })
        .property_get<Block, const char*>("DescriptionID", [](const Block& b) -> const char* {
            return b.descriptionId.c_str();
        })
        .method("setDestroyTime", l_Block_setDestroyTime)
        .method("setExplodeable", l_Block_setExplodeable)
        .method("setLightEmission", l_Block_setLightEmission)
        .method("setLightBlock", l_Block_setLightBlock)
        .method("setSolid", l_Block_setSolid)
        .method("setPushesOutItems", l_Block_setPushesOutItems)
        .method("setSoundType", l_Block_setSoundType)
        .method("setRenderLayer", l_Block_setRenderLayer)
        .method("setVisualShape", l_Block_setVisualShape)
        .method("getItemInstance", l_Block_getItemInstance)
        .build();

    lua_getglobal(L, "Game");
    lua_newtable(L); // Blocks

    /* @doc:v2
    @table Game.Blocks.RenderLayers
    @desc Render layer pass constants
    */
    lua_newtable(L);
    lua_pushinteger(L, 0); lua_setfield(L, -2, "SOLID");
    lua_pushinteger(L, 1); lua_setfield(L, -2, "ALPHA_TEST_MIPPED");
    lua_pushinteger(L, 2); lua_setfield(L, -2, "ALPHA_TEST");
    lua_pushinteger(L, 3); lua_setfield(L, -2, "TRANSLUCENT");
    lua_pushinteger(L, 7); lua_setfield(L, -2, "CROPS");
    lua_setfield(L, -2, "RenderLayers");

    /* @doc:v2
    @table Game.Blocks.Materials
    @desc Built-in block material constants
    */
    lua_newtable(L);
    lua_pushinteger(L, 0); lua_setfield(L, -2, "AIR");
    lua_pushinteger(L, 1); lua_setfield(L, -2, "DIRT");
    lua_pushinteger(L, 2); lua_setfield(L, -2, "WOOD");
    lua_pushinteger(L, 3); lua_setfield(L, -2, "STONE");
    lua_pushinteger(L, 4); lua_setfield(L, -2, "METAL");
    lua_pushinteger(L, 5); lua_setfield(L, -2, "WATER");
    lua_pushinteger(L, 6); lua_setfield(L, -2, "LAVA");
    lua_pushinteger(L, 7); lua_setfield(L, -2, "LEAVES");
    lua_pushinteger(L, 8); lua_setfield(L, -2, "PLANT");
    lua_pushinteger(L, 14); lua_setfield(L, -2, "SAND");
    lua_pushinteger(L, 16); lua_setfield(L, -2, "GLASS");
    lua_pushinteger(L, 27); lua_setfield(L, -2, "WEB");
    lua_pushinteger(L, 32); lua_setfield(L, -2, "SLIME");
    lua_setfield(L, -2, "Materials");

    /* @doc:v2
    @table Game.Blocks.SoundTypes
    @desc Built-in sound type constants
    */
    lua_newtable(L);
    lua_pushinteger(L, SoundType::Wood); lua_setfield(L, -2, "WOOD");
    lua_pushinteger(L, SoundType::Gravel); lua_setfield(L, -2, "GRAVEL");
    lua_pushinteger(L, SoundType::Stone); lua_setfield(L, -2, "STONE");
    lua_pushinteger(L, SoundType::Stone); lua_setfield(L, -2, "NORMAL");
    lua_pushinteger(L, SoundType::Metal); lua_setfield(L, -2, "METAL");
    lua_pushinteger(L, SoundType::Grass); lua_setfield(L, -2, "GRASS");
    lua_pushinteger(L, SoundType::Sand); lua_setfield(L, -2, "SAND");
    lua_pushinteger(L, SoundType::Cloth); lua_setfield(L, -2, "CLOTH");
    lua_pushinteger(L, SoundType::Glass); lua_setfield(L, -2, "GLASS");
    lua_pushinteger(L, SoundType::Snow); lua_setfield(L, -2, "SNOW");
    lua_pushinteger(L, SoundType::Ladder); lua_setfield(L, -2, "LADDER");
    lua_pushinteger(L, SoundType::Anvil); lua_setfield(L, -2, "ANVIL");
    lua_pushinteger(L, SoundType::Slime); lua_setfield(L, -2, "SLIME");
    lua_pushinteger(L, SoundType::Silent); lua_setfield(L, -2, "SILENT");
    lua_setfield(L, -2, "SoundTypes");

    /* @doc:v2
    @class OnRegisterBlocks: EventClass
    @target Game.Blocks.OnRegisterBlocks
    */
    Core::Event::NewEvent(L, "OnRegisterBlocks");

    luaL_register(L, NULL, blocks_functions);

    lua_setfield(L, -2, "Blocks");
    lua_pop(L, 1);
    return true;
}
