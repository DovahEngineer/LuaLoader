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
