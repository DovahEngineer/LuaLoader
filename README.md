# Summon Object

A Skyrim Special Edition SKSE plugin and Lua mod that adds custom Dragon Shouts for summoning random food, weapons, and world objects directly at your crosshair.

## Overview

With **Summon Object**, custom Dragon Shouts are dynamically registered at runtime without polluting or bloating your `.ess` save files. Simply equip one of the shouts in your Magic menu, aim where you want the item to appear, and shout to summon a random object from your configured pools.

## Included Shouts

- **Summon Random Food:** Conjures a random food or drink item (such as Sweet Rolls, Cheese Wheels, Apple Pie, or Nord Mead) at your crosshair.
- **Summon Random Weapon:** Conjures a random weapon (ranging from Iron Swords to Daedric gear and unique artifacts like Dawnbreaker or Chillrend) at your crosshair.
- **Summon Mystery Item:** Conjures a surprise pick from the combined food and weapon pools at your crosshair.

## Requirements

- **Skyrim Special Edition** (1.6+ / Anniversary Edition or compatible runtime)
- **SKSE64** matching your Skyrim runtime version
- **Address Library for SKSE Plugins**

## Installation

1. Install **SKSE64** and **Address Library for SKSE Plugins**.
2. Install this mod using your preferred mod manager (Mod Organizer 2 or Vortex), or extract the archive directly into your Skyrim `Data/` directory.
3. Launch Skyrim through the SKSE loader (`skse64_loader.exe`).

## How to Use

1. Load an existing save or start a new game—the custom shouts are unlocked automatically.
2. Open the **Magic -> Shouts** menu and equip **Summon Random Food**, **Summon Random Weapon**, or **Summon Mystery Item**.
3. Aim at the ground, table, or area where you want the object to appear.
4. Use the shout to spawn a random item at your crosshair.

## Customization (`main.lua`)

You can customize the item pools, add new Form IDs, or create brand-new shouts by editing `main.lua` in any text editor:

```lua
local FOODS = {
    { id = 0x00064B3D, name = "Sweet Roll" },
    { id = 0x00064B33, name = "Goat Cheese Wheel" },
    { id = 0x00064B34, name = "Eidar Cheese Wheel" }
}

Player.RegisterCustomShout(
    "Summon Random Food",
    "Summons a random food or drink item at your crosshair.",
    function()
        local pick = FOODS[math.random(#FOODS)]
        Player.PlaceObjectAtCrosshair(pick.id)
    end
)
```

### Popular Base-Game Form IDs

| Form ID | Object |
| :--- | :--- |
| `0x00064B3D` | Sweet Roll |
| `0x00064B33` | Goat Cheese Wheel |
| `0x00064B34` | Eidar Cheese Wheel |
| `0x000139B9` | Daedric Sword |
| `0x0004E4EE` | Dawnbreaker |
| `0x000F3923` | Treasure Chest (Empty) |

> **Tip:** You can find any item or object's Form ID in-game by opening the console (`~`) and typing `help "object name" 0`.

## Building from Source

- Built with **C++23**, **Xmake**, and **CommonLibSSE-NG** + **sol2**.
- Ensure `SKSE` / `CommonLibSSE-NG` dependencies are configured in `xmake.lua` before building.

## License

Copyright (C) 2026 `DovahEngineer`

This program is free software: you can redistribute it and/or modify it under the terms of the **GNU General Public License** as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but **WITHOUT ANY WARRANTY**; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the [GNU General Public License](LICENSE.txt) for more details.