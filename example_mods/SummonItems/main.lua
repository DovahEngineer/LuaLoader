--[[
  Summon Object - Custom Dragon Shout definitions for summoning random items.
  Copyright (C) 2026 <Your Name / Handle>

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <https://gnu.org>.
--]]

local FOODS = {
    { id = 0x00064B3D, name = "Sweet Roll" },
    { id = 0x00064B33, name = "Goat Cheese Wheel" },
    { id = 0x00064B34, name = "Eidar Cheese Wheel" },
    { id = 0x00064B3F, name = "Cabbage" },
    { id = 0x00064B2E, name = "Red Apple" },
    { id = 0x00064B43, name = "Apple Pie" },
    { id = 0x00065C97, name = "Bread" },
    { id = 0x000F4320, name = "Elsweyr Fondue" },
    { id = 0x000669A3, name = "Mammoth Cheese Bowl" },
    { id = 0x00034C5D, name = "Nord Mead" },
    { id = 0x000508CA, name = "Honningbrew Mead" },
    { id = 0x0002C35A, name = "Black-Briar Mead" }
}

local WEAPONS = {
    { id = 0x00012EB7, name = "Iron Sword" },
    { id = 0x00013989, name = "Steel Sword" },
    { id = 0x00013999, name = "Dwarven Sword" },
    { id = 0x000139A1, name = "Elven Sword" },
    { id = 0x000139A9, name = "Glass Sword" },
    { id = 0x000139B1, name = "Ebony Sword" },
    { id = 0x000139B9, name = "Daedric Sword" },
    { id = 0x0001397E, name = "Iron Dagger" },
    { id = 0x000139B6, name = "Daedric Dagger" },
    { id = 0x000139B7, name = "Daedric Greatsword" },
    { id = 0x000139B5, name = "Daedric Bow" },
    { id = 0x0004E4EE, name = "Dawnbreaker" },
    { id = 0x000F8318, name = "Chillrend" },
    { id = 0x000240D2, name = "Mehrunes' Razor" }
}

-- Combined pool for the mystery shout
local ALL_ITEMS = {}
for _, item in ipairs(FOODS) do table.insert(ALL_ITEMS, item) end
for _, item in ipairs(WEAPONS) do table.insert(ALL_ITEMS, item) end

local function SummonRandomFromList(list, label)
    local pick = list[math.random(#list)]
    print(string.format("[RandomSummon] (%s) Summoning: %s (0x%08X)", label, pick.name, pick.id))
    Player.PlaceObjectAtCrosshair(pick.id)
end

local function RegisterShouts()
    math.randomseed(os.time())

    -- 1. Summon Random Food
    Player.RegisterCustomShout(
        "Summon Random Food",
        "Summons a random food or drink item at your crosshair.",
        function()
            SummonRandomFromList(FOODS, "Food")
        end
    )

    -- 2. Summon Random Weapon
    Player.RegisterCustomShout(
        "Summon Random Weapon",
        "Summons a random weapon at your crosshair.",
        function()
            SummonRandomFromList(WEAPONS, "Weapon")
        end
    )

    -- 3. Summon Mystery Item (Food OR Weapon)
    Player.RegisterCustomShout(
        "Summon Mystery Item",
        "Summons either a random food or a random weapon at your crosshair.",
        function()
            SummonRandomFromList(ALL_ITEMS, "Mystery")
        end
    )
end

RegisterForEvent("SaveLoaded", function()
    RegisterShouts()
end)

RegisterForEvent("DataLoaded", function()
    --RegisterShouts()
end)
