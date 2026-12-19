#include "pch.h"

#include "Utilities/Logger.h"
#include "Core/ModManager.h"

namespace
{
    std::unique_ptr<ModManager> modManager;

    std::filesystem::path modsDirectory;
}

void OnSKSEMessage(SKSE::MessagingInterface::Message* a_msg)
{
    if(!a_msg) return;

    if (a_msg->type == SKSE::MessagingInterface::kPostLoadGame || a_msg->type == SKSE::MessagingInterface::kNewGame) 
    {
        modManager->Reset();
        modManager->LoadMods(modsDirectory);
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
