-- This template assumes it is used in conjunction with LunaCoreAPI

local LOGGER = CoreAPI.Utils.Logger.newLogger("copperage")

local testModReg = CoreAPI.Items.newItemRegistry("copperage") -- This must be the same as the mod name in mod.json
-- Core load mods names as lowercase, so use your mod name as lowercase

local CopperTier = Game.Items.newToolTier()
CopperTier.MiningLevel = 1
CopperTier.Durability = 191
CopperTier.MiningEfficiency = 5
CopperTier.DamageBonus = 1
CopperTier.Enchantability = 13

local COPPER_INGOT = testModReg:registerItem("copper_ingot", 254, {
    textureID = "copperage:copper_ingot", -- The ID used in the folder assets/items
})

local COPPER_PICKAXE = testModReg:registerPickaxe("copper_pickaxe", 253, CopperTier, {
    textureID = "copperage:copper_pickaxe",
    stackSize = 1
})

local COPPER_SWORD = testModReg:registerSword("copper_sword", 251, CopperTier, {
    textureID = "copperage:copper_sword",
    stackSize = 1
})

local AMETHYST_SHARD = testModReg:registerItem("amethyst_shard", 252, {
    textureID = "copperage:amethyst_shard"
})


CoreAPI.ItemGroups.registerEntries(CoreAPI.ItemGroups.FOOD_MINERALS, function (entries)
    entries:addBefore(COPPER_INGOT, "iron_ingot")
    entries:addAfter(AMETHYST_SHARD, "iron_nugget")
end)

CoreAPI.ItemGroups.registerEntries(CoreAPI.ItemGroups.TOOLS, function (entries)
    entries:addAfter(COPPER_SWORD, "stone_hoe")
    entries:addAfter(COPPER_PICKAXE, COPPER_SWORD)
end)

Game.Recipes.OnRegisterRecipes:Connect(function (recipesTable)
    local stick = CoreAPI.Items.getItem("stick")
    if stick then
        Game.Recipes.registerShapedRecipe(recipesTable, COPPER_PICKAXE:assertInstance(), 2, 50, "XXX", " # ", " # ", {
            {"X", COPPER_INGOT:assertInstance()},
            {"#", stick:getInstance()}
        })
    end
end)
