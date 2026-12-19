#include "pch.h"

#include "Utilities/Logger.h"
#include "Core/ModManager.h"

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

            logger::info("DataLoaded received.");

            modManager->LoadMods(modsDirectory);

            modsLoaded = true;

            modManager->DispatchEvent("DataLoaded");

            break;
        }

        case SKSE::MessagingInterface::kPreLoadGame:
        {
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

    logger::info("================================");
    logger::info("LuaLoader starting...");
    logger::info("================================");

    logger::info("Lua runtime initialized successfully.");

    logger::info("================================");
    logger::info("LuaLoader loaded successfully.");
    logger::info("================================");

    modManager = std::make_unique<ModManager>();

    modsDirectory =
        std::filesystem::current_path() /
        "Data" / "SKSE" / "Plugins" / "LuaMods";

    auto messaging = SKSE::GetMessagingInterface();
    if (!messaging->RegisterListener(OnSKSEMessage)) {
        return false;
    }

    return true;
}
