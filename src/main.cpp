/*
 * Summon Items - An SKSE plugin with Lua bindings for summoning custom items via Dragon Shouts.
 * Copyright (C) 2026 <Your Name / Handle>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://gnu.org>.
 */


#include "pch.h"

#include "Utilities/Logger.h"
#include "Core/ModManager.h"
#include "Bindings/P/Player.h"

namespace
{
    std::unique_ptr<ModManager> modManager;

    std::filesystem::path modsDirectory;

    bool modsLoaded = false;
}

void OnSKSEMessage(SKSE::MessagingInterface::Message* a_msg)
{
    if (!a_msg || !modManager) {
        return;
    }

    switch (a_msg->type)
    {
        case SKSE::MessagingInterface::kDataLoaded:
        {
            if (modsLoaded) {
                return;
            }

            LOG_INFO("DataLoaded received.");

            modManager->LoadMods(modsDirectory);

            modsLoaded = true;

            modManager->DispatchEvent("DataLoaded");

            break;
        }

        case SKSE::MessagingInterface::kSaveGame:
        {
            // Player::OnPreSaveGame();

            // if (auto* taskInterface = SKSE::GetTaskInterface()) {
            //     taskInterface->AddTask([]() {
            //         Player::OnPostSaveGame();
            //     });
            // }

            break;
        }

        case SKSE::MessagingInterface::kPreLoadGame:
        {
            // Player::ClearCustomShoutsOnLoad();

            if (modsLoaded) {
                modManager->DispatchEvent("PreLoadGame");
            }

            break;
        }

        case SKSE::MessagingInterface::kPostLoadGame:
        {
            if (modsLoaded) {
                modManager->DispatchEvent("SaveLoaded");
            }

            break;
        }

        case SKSE::MessagingInterface::kNewGame:
        {
            // Player::ClearCustomShoutsOnLoad();

            if (modsLoaded) {
                modManager->DispatchEvent("NewGame");
            }

            break;
        }

        default:
            break;
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* skse)
{
    SKSE::Init(skse);

    if (!logger::Initialize()) {
        return false;
    }

    LOG_INFO("Runtime initialized successfully.");

    modManager = std::make_unique<ModManager>();

    modsDirectory =
        std::filesystem::current_path() /
        "Data" / "SKSE" / "Plugins" / "Mods";

    auto messaging = SKSE::GetMessagingInterface();
    
    if (!messaging->RegisterListener(OnSKSEMessage)) {
        return false;
    }

    return true;
}
