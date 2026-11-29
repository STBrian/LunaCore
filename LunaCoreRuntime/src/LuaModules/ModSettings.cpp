#include "LuaModules.hpp"
#include "CoreGlobals.hpp"
#include "Core/Debug.hpp"
#include "Core/ModSettings.hpp"
#include "Core/Utils/Utils.hpp"
#include "Helpers/LuaObject.hpp"

using namespace Core;

// ----------------------------------------------------------------------------

//!include LunaCoreRuntime/src/LuaModules/LoadModules.cpp

/* @doc:v2
@module Core.ModSettings
@desc In-game mod settings configuration and menu integration
*/

/* @doc:v2
@class ModSettings
@desc Represents a mod settings configuration instance
*/

// ----------------------------------------------------------------------------
// ModSettingsManager implementation
// ----------------------------------------------------------------------------

ModSettingsManager& ModSettingsManager::getInstance() {
    static ModSettingsManager instance;
    return instance;
}

ModSettingsConfig* ModSettingsManager::getOrCreateConfig(const std::string& modId) {
    std::string lowerId = modId;
    Core::Utils::toLower(lowerId);
    auto it = mConfigs.find(lowerId);
    if (it == mConfigs.end()) {
        mConfigs[lowerId] = ModSettingsConfig{lowerId, {}, LUA_NOREF};
    }
    return &mConfigs[lowerId];
}

ModSettingsConfig* ModSettingsManager::getConfig(const std::string& modId) {
    std::string lowerId = modId;
    Core::Utils::toLower(lowerId);
    auto it = mConfigs.find(lowerId);
    if (it != mConfigs.end()) {
        return &it->second;
    }
    return nullptr;
}

bool ModSettingsManager::hasSettings(const std::string& modId) {
    ModSettingsConfig* cfg = getConfig(modId);
    return cfg != nullptr && cfg->hasSettings();
}

void ModSettingsManager::notifyClose(const std::string& modId) {
    ModSettingsConfig* cfg = getConfig(modId);
    if (!cfg || cfg->onCloseCallbackRef == LUA_NOREF || !Lua_global) {
        return;
    }

    if (!Lua_Global_Mut.try_lock()) {
        return;
    }

    lua_rawgeti(Lua_global, LUA_REGISTRYINDEX, cfg->onCloseCallbackRef);
    if (lua_isfunction(Lua_global, -1)) {
        lua_newtable(Lua_global);
        for (const auto& item : cfg->items) {
            switch (item.type) {
                case SettingType::Toggle:
                    lua_pushboolean(Lua_global, item.boolValue);
                    lua_setfield(Lua_global, -2, item.id.c_str());
                    break;
                case SettingType::Slider:
                    lua_pushnumber(Lua_global, (lua_Number)item.floatValue);
                    lua_setfield(Lua_global, -2, item.id.c_str());
                    break;
                case SettingType::Dropdown:
                    if (item.selectedIndex >= 0 && item.selectedIndex < (int)item.options.size()) {
                        lua_pushstring(Lua_global, item.options[item.selectedIndex].c_str());
                    } else {
                        lua_pushnil(Lua_global);
                    }
                    lua_setfield(Lua_global, -2, item.id.c_str());
                    break;
                case SettingType::Button:
                    break;
            }
        }

        if (lua_pcall(Lua_global, 1, 0, 0) != 0) {
            std::string err = lua_tostring(Lua_global, -1);
            Core::Debug::LogError("ModSettings onClose error: " + err);
            lua_pop(Lua_global, 1);
        }
    } else {
        lua_pop(Lua_global, 1);
    }

    Lua_Global_Mut.unlock();
}

void ModSettingsManager::triggerButton(int callbackRef) {
    if (callbackRef == LUA_NOREF || !Lua_global) {
        return;
    }

    if (!Lua_Global_Mut.try_lock()) {
        return;
    }

    lua_rawgeti(Lua_global, LUA_REGISTRYINDEX, callbackRef);
    if (lua_isfunction(Lua_global, -1)) {
        if (lua_pcall(Lua_global, 0, 0, 0) != 0) {
            std::string err = lua_tostring(Lua_global, -1);
            Core::Debug::LogError("ModSettings button callback error: " + err);
            lua_pop(Lua_global, 1);
        }
    } else {
        lua_pop(Lua_global, 1);
    }

    Lua_Global_Mut.unlock();
}

void ModSettingsManager::registerActiveScreen(IModSettingsScreen* screen) {
    mActiveScreen = screen;
}

void ModSettingsManager::unregisterActiveScreen(IModSettingsScreen* screen) {
    if (mActiveScreen == screen) {
        mActiveScreen = nullptr;
    }
}

void ModSettingsManager::notifySettingChanged(const std::string& modId) {
    if (!mActiveScreen) {
        return;
    }

    std::string activeMod = mActiveScreen->getModId();
    Core::Utils::toLower(activeMod);

    std::string targetMod = modId;
    Core::Utils::toLower(targetMod);

    if (activeMod == targetMod) {
        mActiveScreen->refreshUI();
    }
}

// ----------------------------------------------------------------------------
// Lua bindings for ModSettings instance
// ----------------------------------------------------------------------------

/* @doc:v2
@method ModSettings:addToggle(id: string, label: string, [defaultVal]: boolean): ModSettings
@desc Adds a toggle switch setting to the settings screen
@param id string Unique identifier for this setting
@param label string Display label shown in the UI
@param defaultVal boolean? Initial toggle state (defaults to false)
@return ModSettings Returns self for method chaining
*/
static int l_ModSettings_addToggle(lua_State* L) {
    ModSettingsConfig* obj = LuaObjectUtils::CheckObject<ModSettingsConfig>(L, 1, "ModSettings").get();
    if (!obj) return luaL_error(L, "Invalid ModSettings object");

    const char* id = luaL_checkstring(L, 2);
    const char* label = luaL_checkstring(L, 3);
    bool defaultVal = false;
    if (lua_gettop(L) >= 4) {
        defaultVal = lua_toboolean(L, 4);
    }

    SettingItem item;
    item.type = SettingType::Toggle;
    item.id = id;
    item.label = label;
    item.boolValue = defaultVal;
    obj->items.push_back(item);

    lua_pushvalue(L, 1);
    return 1;
}

/* @doc:v2
@method ModSettings:addSlider(id: string, label: string, minVal: number, maxVal: number, [defaultVal]: number, [step]: number): ModSettings
@desc Adds a numeric slider setting to the settings screen
@param id string Unique identifier for this setting
@param label string Display label shown in the UI
@param minVal number Minimum selectable value
@param maxVal number Maximum selectable value
@param defaultVal number? Initial slider value (defaults to minVal)
@param step number? Value increment step (defaults to 1.0)
@return ModSettings Returns self for method chaining
*/
static int l_ModSettings_addSlider(lua_State* L) {
    ModSettingsConfig* obj = LuaObjectUtils::CheckObject<ModSettingsConfig>(L, 1, "ModSettings").get();
    if (!obj) return luaL_error(L, "Invalid ModSettings object");

    const char* id = luaL_checkstring(L, 2);
    const char* label = luaL_checkstring(L, 3);
    float minVal = (float)luaL_checknumber(L, 4);
    float maxVal = (float)luaL_checknumber(L, 5);
    float defaultVal = minVal;
    if (lua_gettop(L) >= 6 && !lua_isnil(L, 6)) {
        defaultVal = (float)lua_tonumber(L, 6);
    }
    float step = 1.0f;
    if (lua_gettop(L) >= 7 && !lua_isnil(L, 7)) {
        step = (float)lua_tonumber(L, 7);
    }

    SettingItem item;
    item.type = SettingType::Slider;
    item.id = id;
    item.label = label;
    item.minValue = minVal;
    item.maxValue = maxVal;
    item.floatValue = defaultVal;
    item.step = step;
    obj->items.push_back(item);

    lua_pushvalue(L, 1);
    return 1;
}

/* @doc:v2
@method ModSettings:addDropdown(id: string, label: string, options: string[], [defaultIndex]: integer): ModSettings
@desc Adds a dropdown option selector to the settings screen
@param id string Unique identifier for this setting
@param label string Display label shown in the UI
@param options string[] Array of available string options
@param defaultIndex integer? 1-based index of the default option (defaults to 1)
@return ModSettings Returns self for method chaining
*/
static int l_ModSettings_addDropdown(lua_State* L) {
    ModSettingsConfig* obj = LuaObjectUtils::CheckObject<ModSettingsConfig>(L, 1, "ModSettings").get();
    if (!obj) return luaL_error(L, "Invalid ModSettings object");

    const char* id = luaL_checkstring(L, 2);
    const char* label = luaL_checkstring(L, 3);
    luaL_checktype(L, 4, LUA_TTABLE);

    int defaultIndex = 1;
    if (lua_gettop(L) >= 5 && !lua_isnil(L, 5)) {
        defaultIndex = (int)luaL_checkinteger(L, 5);
    }

    std::vector<std::string> options;
    int tableLen = lua_objlen(L, 4);
    for (int i = 1; i <= tableLen; i++) {
        lua_rawgeti(L, 4, i);
        if (lua_isstring(L, -1)) {
            options.push_back(lua_tostring(L, -1));
        }
        lua_pop(L, 1);
    }

    SettingItem item;
    item.type = SettingType::Dropdown;
    item.id = id;
    item.label = label;
    item.options = options;
    item.selectedIndex = (defaultIndex > 0 && defaultIndex <= (int)options.size()) ? (defaultIndex - 1) : 0;
    obj->items.push_back(item);

    lua_pushvalue(L, 1);
    return 1;
}

/* @doc:v2
@method ModSettings:addButton(id: string, label: string, callback: function): ModSettings
@desc Adds a button with a click callback to the settings screen
@param id string Unique identifier for this button
@param label string Display label shown on the button
@param callback function Callback function triggered when the button is clicked
@return ModSettings Returns self for method chaining
*/
static int l_ModSettings_addButton(lua_State* L) {
    ModSettingsConfig* obj = LuaObjectUtils::CheckObject<ModSettingsConfig>(L, 1, "ModSettings").get();
    if (!obj) return luaL_error(L, "Invalid ModSettings object");

    const char* id = luaL_checkstring(L, 2);
    const char* label = luaL_checkstring(L, 3);
    if (!lua_isfunction(L, 4)) {
        return luaL_error(L, "Expected function callback for button");
    }

    lua_pushvalue(L, 4);
    int ref = luaL_ref(L, LUA_REGISTRYINDEX);

    SettingItem item;
    item.type = SettingType::Button;
    item.id = id;
    item.label = label;
    item.luaCallbackRef = ref;
    obj->items.push_back(item);

    lua_pushvalue(L, 1);
    return 1;
}

/* @doc:v2
@method ModSettings:onClose(callback: function): ModSettings
@desc Registers a callback function triggered when the mod settings screen is closed. The callback receives a table containing current key-value pairs of all settings
@param callback function Callback function called with settings table when screen is closed
@return ModSettings Returns self for method chaining
*/
static int l_ModSettings_onClose(lua_State* L) {
    ModSettingsConfig* obj = LuaObjectUtils::CheckObject<ModSettingsConfig>(L, 1, "ModSettings").get();
    if (!obj) return luaL_error(L, "Invalid ModSettings object");

    if (!lua_isfunction(L, 2)) {
        return luaL_error(L, "Expected function callback for onClose");
    }

    if (obj->onCloseCallbackRef != LUA_NOREF) {
        luaL_unref(L, LUA_REGISTRYINDEX, obj->onCloseCallbackRef);
    }

    lua_pushvalue(L, 2);
    obj->onCloseCallbackRef = luaL_ref(L, LUA_REGISTRYINDEX);

    lua_pushvalue(L, 1);
    return 1;
}

/* @doc:v2
@method ModSettings:get(id: string): any
@desc Retrieves the current value of a setting by its identifier
@param id string Setting identifier
@return any Current value of the setting (boolean, number, string) or nil if not found
*/
static int l_ModSettings_get(lua_State* L) {
    ModSettingsConfig* obj = LuaObjectUtils::CheckObject<ModSettingsConfig>(L, 1, "ModSettings").get();
    if (!obj) return luaL_error(L, "Invalid ModSettings object");

    const char* id = luaL_checkstring(L, 2);
    SettingItem* item = obj->findItem(id);
    if (!item) {
        lua_pushnil(L);
        return 1;
    }

    switch (item->type) {
        case SettingType::Toggle:
            lua_pushboolean(L, item->boolValue);
            return 1;
        case SettingType::Slider:
            lua_pushnumber(L, item->floatValue);
            return 1;
        case SettingType::Dropdown:
            if (item->selectedIndex >= 0 && item->selectedIndex < (int)item->options.size()) {
                lua_pushstring(L, item->options[item->selectedIndex].c_str());
            } else {
                lua_pushnil(L);
            }
            return 1;
        case SettingType::Button:
            lua_pushnil(L);
            return 1;
    }
    return 0;
}

/* @doc:v2
@method ModSettings:set(id: string, value: any): ModSettings
@desc Updates the value of an existing setting and refreshes the active UI if open
@param id string Setting identifier
@param value any New value to set (boolean for toggle, number for slider, integer/string for dropdown)
@return ModSettings Returns self for method chaining
*/
static int l_ModSettings_set(lua_State* L) {
    ModSettingsConfig* obj = LuaObjectUtils::CheckObject<ModSettingsConfig>(L, 1, "ModSettings").get();
    if (!obj) return luaL_error(L, "Invalid ModSettings object");

    const char* id = luaL_checkstring(L, 2);
    SettingItem* item = obj->findItem(id);
    if (!item) {
        return luaL_error(L, "Setting '%s' not found", id);
    }

    switch (item->type) {
        case SettingType::Toggle:
            item->boolValue = lua_toboolean(L, 3);
            break;
        case SettingType::Slider:
            item->floatValue = (float)luaL_checknumber(L, 3);
            if (item->floatValue < item->minValue) item->floatValue = item->minValue;
            if (item->floatValue > item->maxValue) item->floatValue = item->maxValue;
            break;
        case SettingType::Dropdown:
            if (lua_isnumber(L, 3)) {
                int idx = (int)lua_tointeger(L, 3) - 1;
                if (idx >= 0 && idx < (int)item->options.size()) item->selectedIndex = idx;
            } else if (lua_isstring(L, 3)) {
                std::string val = lua_tostring(L, 3);
                for (size_t i = 0; i < item->options.size(); i++) {
                    if (item->options[i] == val) {
                        item->selectedIndex = (int)i;
                        break;
                    }
                }
            }
            break;
        case SettingType::Button:
            break;
    }

    ModSettingsManager::getInstance().notifySettingChanged(obj->modId);

    lua_pushvalue(L, 1);
    return 1;
}

// ----------------------------------------------------------------------------
// Core.ModSettings static functions
// ----------------------------------------------------------------------------

/* @doc:v2
@func Core.ModSettings.createSettings([modId]: string): ModSettings
@desc Creates or retrieves the ModSettings configuration instance for a mod
@param modId string? Optional mod identifier (defaults to current loading mod)
@return ModSettings ModSettings configuration object
*/
/* @doc:v2
@func Core.ModSettings.create([modId]: string): ModSettings
@desc Alias of createSettings. Creates or retrieves the ModSettings configuration instance for a mod
@param modId string? Optional mod identifier (defaults to current loading mod)
@return ModSettings ModSettings configuration object
@see Core.ModSettings.createSettings
*/
static int l_ModSettings_createSettings(lua_State* L) {
    std::string modId;
    if (lua_gettop(L) >= 1 && lua_isstring(L, 1)) {
        modId = lua_tostring(L, 1);
    } else {
        modId = currentLoadingMod;
    }

    if (modId.empty()) {
        return luaL_error(L, "Mod name could not be determined for ModSettings. Please provide the modid manually");
    }

    ModSettingsConfig* cfg = ModSettingsManager::getInstance().getOrCreateConfig(modId);
    LuaObjectUtils::NewObject(L, "ModSettings", cfg);
    return 1;
}

/* @doc:v2
@func Core.ModSettings.getSettings([modId]: string): ModSettings?
@desc Gets the existing ModSettings configuration instance for a mod, or nil if none exists
@param modId string? Optional mod identifier (defaults to current loading mod)
@return ModSettings? ModSettings configuration object or nil
*/
static int l_ModSettings_getSettings(lua_State* L) {
    std::string modId;
    if (lua_gettop(L) >= 1 && lua_isstring(L, 1)) {
        modId = lua_tostring(L, 1);
    } else {
        modId = currentLoadingMod;
    }

    if (modId.empty()) {
        return luaL_error(L, "Mod name could not be determined for ModSettings. Please provide the modid manually");
    }

    ModSettingsConfig* cfg = ModSettingsManager::getInstance().getConfig(modId);
    if (!cfg) {
        lua_pushnil(L);
        return 1;
    }

    LuaObjectUtils::NewObject(L, "ModSettings", cfg);
    return 1;
}

/* @doc:v2
@func Core.ModSettings.hasSettings([modId]: string): boolean
@desc Checks whether a mod has any configured settings items
@param modId string? Optional mod identifier (defaults to current loading mod)
@return boolean True if mod has configured settings
*/
static int l_ModSettings_hasSettings(lua_State* L) {
    std::string modId;
    if (lua_gettop(L) >= 1 && lua_isstring(L, 1)) {
        modId = lua_tostring(L, 1);
    } else {
        modId = currentLoadingMod;
    }

    bool has = ModSettingsManager::getInstance().hasSettings(modId);
    lua_pushboolean(L, has);
    return 1;
}

static const luaL_Reg mod_settings_functions[] =
{
    {"createSettings", l_ModSettings_createSettings},
    {"create", l_ModSettings_createSettings},
    {"getSettings", l_ModSettings_getSettings},
    {"hasSettings", l_ModSettings_hasSettings},
    {NULL, NULL}
};

bool Core::Module::RegisterModSettingsModule(lua_State *L) {
    ClassBuilder<ModSettingsConfig>(L, "ModSettings")
        .method("addToggle", l_ModSettings_addToggle)
        .method("addSlider", l_ModSettings_addSlider)
        .method("addDropdown", l_ModSettings_addDropdown)
        .method("addButton", l_ModSettings_addButton)
        .method("onClose", l_ModSettings_onClose)
        .method("get", l_ModSettings_get)
        .method("set", l_ModSettings_set)
        .build();

    lua_getglobal(L, "Core");
    luaC_register_field(L, mod_settings_functions, "ModSettings");
    lua_pop(L, 1);
    return true;
}
