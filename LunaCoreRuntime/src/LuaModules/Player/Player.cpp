#include "LuaModules.hpp"

#include <algorithm>
#include <CTRPluginFramework.hpp>
#include "MC3DSPluginFramework.hpp"
#include "Minecraft/Common/Client/Input/ClientInputHandler.hpp"
#include "string_hash.hpp"

#include "Helpers/LuaCustomTable.hpp"
#include "Helpers/LuaObject.hpp"

#include "Enums.hpp"

namespace CTRPF = CTRPluginFramework;

enum player_offsets : u32 {
    playerReachDistance = 0x100000 + 0x54FB68,
    playerSwimSpeed = 0x100000 + 0x3EA090,
};

static MC3DSPluginFramework::ClientInputHandler* safeClientInputHandlerGet() {
    auto client = MC3DSPluginFramework::Facade::getClient();
    if (!client)
        return nullptr;
    auto& input = client->getClientInputHandler();
    return input.mMoveInputHandler.get() ? &input : nullptr;
}

static void setEntitySharedFlag(MC3DSPluginFramework::Entity* entity,
                                MC3DSPluginFramework::SynchedEntityData::EntitySharedFlag flag,
                                bool value) {
    if (!entity) return;
    reinterpret_cast<void(*)(MC3DSPluginFramework::Entity*, int, bool)>(0x005EA950)(
        entity, static_cast<int>(flag), value);
}

static void setEntityWasInWater(MC3DSPluginFramework::Entity* entity, bool value) {
    if (!entity) return;
    // Entity::mWasInWater is protected at +0x2DE in MC3DSPluginFramework::Entity
    *reinterpret_cast<bool*>(reinterpret_cast<u32>(entity) + 0x2DE) = value;
}

static u8* getSprintDelayPtr(MC3DSPluginFramework::LocalPlayer* ply) {
    if (!ply) return nullptr;
    // LocalPlayer sprint delay timer byte at +0x1A28 (not yet mapped in MC3DSPluginFramework::LocalPlayer)
    return reinterpret_cast<u8*>(reinterpret_cast<u32>(ply) + 0x1A28);
}

static float getAttrCurrent(MC3DSPluginFramework::LocalPlayer* ply,
                            const MC3DSPluginFramework::Attribute& attr,
                            float fallback) {
    if (!ply) return fallback;
    auto* inst = ply->tryGetAttributeInstance(attr);
    return inst ? inst->getCurrentValue() : fallback;
}

static float getAttrMax(MC3DSPluginFramework::LocalPlayer* ply,
                        const MC3DSPluginFramework::Attribute& attr,
                        float fallback) {
    if (!ply) return fallback;
    auto* inst = ply->tryGetAttributeInstance(attr);
    return inst ? inst->getValue(1) : fallback;
}

static void setAttrCurrent(MC3DSPluginFramework::LocalPlayer* ply,
                           const MC3DSPluginFramework::Attribute& attr,
                           float value) {
    if (!ply) return;
    if (auto* inst = ply->tryGetAttributeInstance(attr))
        inst->setCurrentValue(value);
}

static void setAttrMax(MC3DSPluginFramework::LocalPlayer* ply,
                       const MC3DSPluginFramework::Attribute& attr,
                       float value) {
    if (!ply) return;
    if (auto* inst = ply->tryGetAttributeInstance(attr))
        inst->setValue(1, value);
}

// ----------------------------------------------------------------------------

//!include LunaCoreRuntime/src/LuaModules/LoadModules.cpp

/* @doc:v2
@module Game.LocalPlayer
@desc Local player entity state, movement, and camera control
*/

// ----------------------------------------------------------------------------

/* @doc:v2
@module Game.LocalPlayer.Position
@desc Local player position management
*/

static MC3DSPluginFramework::Vec3<float> *safePlayerPositionGet() {
    auto ply = MC3DSPluginFramework::Facade::getLocalPlayer();
    if (ply) {
        return &ply->getPos();
    }
    return nullptr;
}

static MC3DSPluginFramework::Vec3<float> *safePlayerVelocityGet() {
    auto ply = MC3DSPluginFramework::Facade::getLocalPlayer();
    if (ply) {
        return &ply->getVelocity();
    }
    return nullptr;
}

/* @doc:v2
@func Game.LocalPlayer.Position.get(): number
@desc Gets local player position
@return number
@return number
@return number
*/
static int l_Player_Position_get(lua_State *L)
{
    auto pos = safePlayerPositionGet();
    if (pos) {
        lua_pushnumber(L, pos->x);
        lua_pushnumber(L, pos->y);
        lua_pushnumber(L, pos->z);
    } else {
        lua_pushnumber(L, 0);
        lua_pushnumber(L, 0);
        lua_pushnumber(L, 0);
    }
    return 3;
}

/* @doc:v2
@func Game.LocalPlayer.Position.set(x: number, y: number, z: number)
@desc Sets player position
@param x number
@param y number
@param z number
*/
static int l_Player_Position_set(lua_State *L)
{
    float x = luaL_checknumber(L, 1);
    float y = luaL_checknumber(L, 2);
    float z = luaL_checknumber(L, 3);
    auto pos = safePlayerPositionGet();
    if (pos) {
        pos->x = x;
        pos->y = y;
        pos->z = z;
    }
    return 0;
}

/* @doc:v2
@func Game.LocalPlayer.Position.add(x: number, y: number, z: number)
@desc Adds X, Y, Z to current player position
@param x number
@param y number
@param z number
*/
static int l_Player_Position_add(lua_State *L)
{
    float x2 = luaL_checknumber(L, 1);
    float y2 = luaL_checknumber(L, 2);
    float z2 = luaL_checknumber(L, 3);
    auto pos = safePlayerPositionGet();
    if (pos) {
        pos->x += x2;
        pos->y += y2;
        pos->z += z2;
    }
    return 0;
}

static const luaL_Reg player_position_methods[] =
{
    {"get", l_Player_Position_get},
    {"set", l_Player_Position_set},
    {"add", l_Player_Position_add},
    {NULL, NULL}
};

// ----------------------------------------------------------------------------

/* @doc:v2
@module Game.LocalPlayer.Velocity
@desc Local player velocity management
*/

/* @doc:v2
@func Game.LocalPlayer.Velocity.get(): number
@desc Gets local player velocity
@return number
@return number
@return number
*/
static int l_Player_Velocity_get(lua_State *L)
{
    auto vel = safePlayerVelocityGet();  
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    if (vel) {
        x = vel->x;
        y = vel->y;
        z = vel->z;
    }
    lua_pushnumber(L, x);
    lua_pushnumber(L, y);
    lua_pushnumber(L, z);
    return 3;
}

/* @doc:v2
@func Game.LocalPlayer.Velocity.set(x: number, y: number, z: number)
@desc Sets player velocity
@param x number
@param y number
@param z number
*/
static int l_Player_Velocity_set(lua_State *L)
{
    auto vel = safePlayerVelocityGet();  
    float x = luaL_checknumber(L, 1);
    float y = luaL_checknumber(L, 2);
    float z = luaL_checknumber(L, 3);
    if (vel) {
        vel->x = x;
        vel->y = y;
        vel->z = z;
    }
    return 0;
}

/* @doc:v2
@func Game.LocalPlayer.Velocity.add(x: number, y: number, z: number)
@desc Adds X, Y, Z velocity to current player velocity
@param x number
@param y number
@param z number
*/
static int l_Player_Velocity_add(lua_State *L)
{
    auto vel = safePlayerVelocityGet();  
    float x = luaL_checknumber(L, 1);
    float y = luaL_checknumber(L, 2);
    float z = luaL_checknumber(L, 3);
    if (vel) {
        vel->x += x;
        vel->y += y;
        vel->z += z;
    }
    return 0;
}

static const luaL_Reg player_velocity_methods[] =
{
    {"get", l_Player_Velocity_get},
    {"set", l_Player_Velocity_set},
    {"add", l_Player_Velocity_add},
    {NULL, NULL}
};

// ----------------------------------------------------------------------------

/* @doc:v2
@const Game.LocalPlayer.OnGround = false
@const Game.LocalPlayer.Sneaking = false
@const Game.LocalPlayer.Jumping = false
@const Game.LocalPlayer.Sprinting = false
@const Game.LocalPlayer.Flying = false
@const Game.LocalPlayer.UnderWater = false
@const Game.LocalPlayer.TouchingWall = false
@const Game.LocalPlayer.Invincible = false
@const Game.LocalPlayer.CanFly = false
@const Game.LocalPlayer.CanConsumeItems = false
@const Game.LocalPlayer.BaseMoveSpeed = 0.0
@const Game.LocalPlayer.MoveSpeed = 0.0
@const Game.LocalPlayer.SwimSpeed = 0.02
@const Game.LocalPlayer.FlySpeed = 0.0
@const Game.LocalPlayer.CurrentHP = 0.0
@const Game.LocalPlayer.MaxHP = 0.0
@const Game.LocalPlayer.CurrentHunger = 0.0
@const Game.LocalPlayer.MaxHunger = 0.0
@const Game.LocalPlayer.CurrentLevel = 0.0
@const Game.LocalPlayer.LevelProgress = 0.0
@const Game.LocalPlayer.Gamemode = 0
@const Game.LocalPlayer.ReachDistance = 0.0
@const Game.LocalPlayer.SprintDelay = 0.0
@const Game.LocalPlayer.Dimension = 0
@const Game.LocalPlayer.Loaded = false
*/
static int l_LocalPlayer_index(lua_State *L)
{
    using Abilities = MC3DSPluginFramework::Abilities;
    using Attribute = MC3DSPluginFramework::Attribute;
    using EntitySharedFlag = MC3DSPluginFramework::SynchedEntityData::EntitySharedFlag;

    if (lua_type(L, 2) != LUA_TSTRING)
        return 0;

    uint32_t key = hash(lua_tostring(L, 2));
    bool valid_key = true;

    auto ply = MC3DSPluginFramework::Facade::getLocalPlayer();

    switch (key) {
        case hash("OnGround"):
            lua_pushboolean(L, ply ? ply->isOnGround() : false);
            break;
        case hash("Sneaking"): {
            auto* input = safeClientInputHandlerGet();
            lua_pushboolean(L, input ? input->isSneaking() : false);
            break;
        }
        case hash("Jumping"): {
            auto* input = safeClientInputHandlerGet();
            lua_pushboolean(L, input ? input->isJumping() : false);
            break;
        }
        case hash("Sprinting"):
            lua_pushboolean(L, ply ? ply->getSharedFlag(EntitySharedFlag::Sprint) : false);
            break;
        case hash("Flying"):
            lua_pushboolean(L, ply ? ply->getAbilities().getBool(Abilities::FLYING) : false);
            break;
        case hash("UnderWater"):
            lua_pushboolean(L, ply ? ply->wasInWater() : false);
            break;
        case hash("TouchingWall"):
            lua_pushboolean(L, ply ? ply->isTouchingWall() : false);
            break;
        case hash("Invincible"):
            lua_pushboolean(L, ply ? ply->getAbilities().getBool(Abilities::INVULNERABLE) : false);
            break;
        case hash("CanFly"):
            lua_pushboolean(L, ply ? ply->getAbilities().getBool(Abilities::MAYFLY) : false);
            break;
        case hash("CanConsumeItems"):
            lua_pushboolean(L, ply ? !ply->getAbilities().getBool(Abilities::INSTABUILD) : true);
            break;
        case hash("BaseMoveSpeed"):
            lua_pushnumber(L, ply ? ply->getAbilities().getFloat(Abilities::WALKSPEED) : 0.0f);
            break;
        case hash("MoveSpeed"):
            lua_pushnumber(L, getAttrCurrent(ply, Attribute::Movement, 0.0f));
            break;
        case hash("SwimSpeed"): {
            float vel;
            CTRPF::Process::ReadFloat(player_offsets::playerSwimSpeed, vel);
            lua_pushnumber(L, vel);
            break;
        }
        case hash("FlySpeed"):
            lua_pushnumber(L, ply ? ply->getAbilities().getFloat(Abilities::FLYSPEED) : 0.0f);
            break;
        case hash("CurrentHP"):
            lua_pushnumber(L, getAttrCurrent(ply, Attribute::Health, -1.0f));
            break;
        case hash("MaxHP"):
            lua_pushnumber(L, getAttrMax(ply, Attribute::Health, -1.0f));
            break;
        case hash("CurrentHunger"):
            lua_pushnumber(L, getAttrCurrent(ply, Attribute::Hunger, 0.0f));
            break;
        case hash("MaxHunger"):
            lua_pushnumber(L, getAttrMax(ply, Attribute::Hunger, 0.0f));
            break;
        case hash("CurrentLevel"):
            lua_pushnumber(L, getAttrCurrent(ply, Attribute::Level, -1.0f));
            break;
        case hash("LevelProgress"):
            lua_pushnumber(L, getAttrCurrent(ply, Attribute::XP, -1.0f));
            break;
        case hash("Gamemode"):
            lua_pushnumber(L, ply ? static_cast<int>(ply->getPlayerGameMode()) : -1);
            break;
        case hash("ReachDistance"): {
            float distance;
            CTRPF::Process::ReadFloat(player_offsets::playerReachDistance, distance);
            lua_pushnumber(L, distance);
            break;
        }
        case hash("SprintDelay"): {
            u8* delayPtr = getSprintDelayPtr(ply);
            lua_pushnumber(L, delayPtr ? static_cast<float>(*delayPtr) / 10.0f : 0.0f);
            break;
        }
        case hash("Dimension"):
            lua_pushnumber(L, ply ? ply->getLastDimensionId() : 0);
            break;
        case hash("Loaded"):
            lua_pushboolean(L, ply != NULL);
            break;
        default:
            valid_key = false;
            break;
    }
    
    return valid_key;
}

static int l_LocalPlayer_newindex(lua_State *L)
{
    using Abilities = MC3DSPluginFramework::Abilities;
    using Attribute = MC3DSPluginFramework::Attribute;
    using EntitySharedFlag = MC3DSPluginFramework::SynchedEntityData::EntitySharedFlag;

    if (lua_type(L, 2) != LUA_TSTRING)
        return LUACT_INVALID_KEY;

    uint32_t key = hash(lua_tostring(L, 2));
    bool valid_key = true;

    auto ply = MC3DSPluginFramework::Facade::getLocalPlayer();

    switch (key) {
        case hash("OnGround"):
            LUACT_CHECKTYPE(L, LUA_TBOOLEAN, 3);
            if (ply)
                ply->setOnGround(lua_toboolean(L, 3));
            break;
        case hash("Sneaking"):
            LUACT_CHECKTYPE(L, LUA_TBOOLEAN, 3);
            if (auto* input = safeClientInputHandlerGet())
                input->setSneaking(lua_toboolean(L, 3));
            break;
        case hash("Jumping"):
            LUACT_CHECKTYPE(L, LUA_TBOOLEAN, 3);
            if (auto* input = safeClientInputHandlerGet())
                input->setJumping(lua_toboolean(L, 3));
            break;
        case hash("Sprinting"):
            LUACT_CHECKTYPE(L, LUA_TBOOLEAN, 3);
            setEntitySharedFlag(ply, EntitySharedFlag::Sprint, lua_toboolean(L, 3));
            break;
        case hash("Flying"):
            LUACT_CHECKTYPE(L, LUA_TBOOLEAN, 3);
            if (ply)
                ply->getAbilities().setBool(Abilities::FLYING, lua_toboolean(L, 3));
            break;
        case hash("UnderWater"):
            LUACT_CHECKTYPE(L, LUA_TBOOLEAN, 3);
            setEntityWasInWater(ply, lua_toboolean(L, 3));
            break;
        case hash("TouchingWall"):
            LUACT_CHECKTYPE(L, LUA_TBOOLEAN, 3);
            if (ply)
                ply->setTouchingWall(lua_toboolean(L, 3));
            break;
        case hash("Invincible"):
            LUACT_CHECKTYPE(L, LUA_TBOOLEAN, 3);
            if (ply)
                ply->getAbilities().setBool(Abilities::INVULNERABLE, lua_toboolean(L, 3));
            break;
        case hash("CanFly"):
            LUACT_CHECKTYPE(L, LUA_TBOOLEAN, 3);
            if (ply)
                ply->getAbilities().setBool(Abilities::MAYFLY, lua_toboolean(L, 3));
            break;
        case hash("CanConsumeItems"):
            LUACT_CHECKTYPE(L, LUA_TBOOLEAN, 3);
            if (ply)
                ply->getAbilities().setBool(Abilities::INSTABUILD, !lua_toboolean(L, 3));
            break;
        case hash("BaseMoveSpeed"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            if (ply)
                ply->getAbilities().setFloat(Abilities::WALKSPEED, std::clamp(static_cast<float>(lua_tonumber(L, 3)), 0.01f, 1.0f));
            break;
        case hash("MoveSpeed"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            setAttrCurrent(ply, Attribute::Movement, static_cast<float>(lua_tonumber(L, 3)));
            break;
        case hash("SwimSpeed"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            CTRPF::Process::WriteFloat(player_offsets::playerSwimSpeed, lua_tonumber(L, 3));
            break;
        case hash("FlySpeed"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            if (ply)
                ply->getAbilities().setFloat(Abilities::FLYSPEED, std::clamp(static_cast<float>(lua_tonumber(L, 3)), 0.01f, 1.0f));
            break;
        case hash("CurrentHP"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            setAttrCurrent(ply, Attribute::Health, static_cast<float>(lua_tonumber(L, 3)));
            break;
        case hash("MaxHP"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            setAttrMax(ply, Attribute::Health, static_cast<float>(lua_tonumber(L, 3)));
            break;
        case hash("CurrentHunger"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            setAttrCurrent(ply, Attribute::Hunger, static_cast<float>(lua_tonumber(L, 3)));
            break;
        case hash("MaxHunger"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            setAttrMax(ply, Attribute::Hunger, static_cast<float>(lua_tonumber(L, 3)));
            break;
        case hash("CurrentLevel"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            setAttrCurrent(ply, Attribute::Level, static_cast<float>(lua_tonumber(L, 3)));
            break;
        case hash("LevelProgress"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            setAttrCurrent(ply, Attribute::XP, static_cast<float>(lua_tonumber(L, 3)));
            break;
        case hash("Gamemode"): {
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            u8 gamemode = static_cast<u8>(lua_tonumber(L, 3));
            if (ply && gamemode <= MC3DSPluginFramework::PlayerGameMode::Spectator_C) {
                ply->setPlayerGameType(gamemode);
                if (gamemode == MC3DSPluginFramework::PlayerGameMode::Survival)
                    ply->getAbilities().setBool(Abilities::FLYING, false);
            }
            break;
        }
        case hash("ReachDistance"):
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            CTRPF::Process::WriteFloat(player_offsets::playerReachDistance, lua_tonumber(L, 3));
            break;
        case hash("SprintDelay"): {
            LUACT_CHECKTYPE(L, LUA_TNUMBER, 3);
            if (u8* delayPtr = getSprintDelayPtr(ply))
                *delayPtr = static_cast<u8>(lua_tonumber(L, 3) * 10.0f);
            break;
        }
        default:
            valid_key = false;
            break;
    }

    if (valid_key) return 0; 
    else return LUACT_INVALID_KEY;
}

/* @doc:v2
@func Game.LocalPlayer.getState(stateId: EntityState): boolean
@desc Checks if the player is currently in the provided state. stateId: The entity state id from Game.Entity.States
@param stateId EntityState
@return boolean
*/
static int l_LocalPlayer_getState(lua_State* L) {
    using EntitySharedFlag = MC3DSPluginFramework::SynchedEntityData::EntitySharedFlag;
    Core::EnumItem* stateId = Core::EnumItemUtils::LuaToEnumItemOrNull(L, 1, "EntityState", true);
    if (!stateId) return lua_error(L);
    auto ply = MC3DSPluginFramework::Facade::getLocalPlayer();
    if (ply) lua_pushboolean(L, ply->getSharedFlag(static_cast<EntitySharedFlag>(stateId->value)));
    else lua_pushboolean(L, false);
    return 1;
}

// ----------------------------------------------------------------------------

bool Core::Module::RegisterLocalPlayerModule(lua_State *L)
{
    LuaCustomTable::RegisterNewCustomTable(L, "LocalPlayer", l_LocalPlayer_index, l_LocalPlayer_newindex);
    LuaCustomTable::GetIndexTable(L, "LocalPlayer");

    luaC_register_field(L, player_position_methods, "Position");
    luaC_register_field(L, player_velocity_methods, "Velocity");

    lua_pushcfunction(L, l_LocalPlayer_getState);
    lua_setfield(L, -2, "getState");

    Core::Module::LocalPlayer::RegisterCameraModule(L);
    Core::Module::LocalPlayer::RegisterInventoryModule(L);

    lua_pop(L, 1); // Pop LocalPlayer index table
    lua_getglobal(L, "Game");
    LuaCustomTable::NewCustomTable(L, "LocalPlayer");
    lua_setfield(L, -2, "LocalPlayer");
    lua_pop(L, 1);

    return true;
}
