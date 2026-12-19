#include "pch.h"

#include <memory>
#include <fstream>
#include <nlohmann/json.hpp>

#include "../Bindings/P/PlayerCharacter.h"
#include "ModManager.h"
#include "ModInstance.h"
#include "Utilities/Logger.h"

using json = nlohmann::json;

ModManager::ModManager()
{}

void ModManager::DispatchEvent(const std::string& eventName)
{
    LOG_INFO("[ModManager]: Dispatching event: {}", eventName);

    for (auto& mod : loadedMods) {
        mod->DispatchEvent(eventName);
    }
}

void ModManager::LoadMods(const std::filesystem::path& directory)
{
    if (auto* eventSource = RE::ScriptEventSourceHolder::GetSingleton()) {
        eventSource->AddEventSink(PlayerCharacter::SpellCastEventSink::GetSingleton());
    }

    if (!std::filesystem::exists(directory)) {
        LOG_WARN("[ModManager]: Mods directory does not exist: {}", directory.string());
        return;
    }

    LOG_INFO("[ModManager]: Scanning Mods: {}", directory.string());

    for (const auto& entry : std::filesystem::directory_iterator(directory)) {
        if (!entry.is_directory()) {
            continue;
        }

        LoadMod(entry.path());
    }

    LOG_INFO("[ModManager]: Finished loading Mods. Loaded: {}", loadedMods.size());
}

bool ModManager::ReadManifest(
    const std::filesystem::path& directory,
    ModInstance& mod)
{
    auto manifestPath = directory / "manifest.json";

    if (!std::filesystem::exists(manifestPath)) {
        LOG_ERROR("[ModManager]: Missing manifest.json: {}", directory.string());
        return false;
    }

    try {
        std::ifstream file(manifestPath);

        if (!file.is_open()) {
            return false;
        }

        json data = json::parse(file);

        if (!data.contains("name") ||
            !data.contains("version") ||
            !data.contains("main")) {
            LOG_ERROR("[ModManager]: Invalid manifest: {}", manifestPath.string());
            return false;
        }

        if (!data["name"].is_string() ||
            !data["version"].is_string() ||
            !data["main"].is_string()) {
            LOG_ERROR("[ModManager]: Invalid manifest field types: {}", manifestPath.string());
            return false;
        }

        mod.name = data["name"].get<std::string>();
        mod.version = data["version"].get<std::string>();
        mod.directory = directory;
        mod.mainFile = directory / data["main"].get<std::string>();

        if (!std::filesystem::exists(mod.mainFile)) {
            LOG_ERROR("[ModManager]: Main Lua file not found: {}", mod.mainFile.string());
            return false;
        }

        return true;
    }
    catch (const std::exception& e) {
        LOG_ERROR("[ModManager]: Manifest parsing failed: {}", e.what());
        return false;
    }
}

bool ModManager::LoadMod(const std::filesystem::path& directory)
{
    ModInstance mod;

    if (!ReadManifest(directory, mod)) {
        return false;
    }

    LOG_INFO("[ModManager]: Loading Mod: {} v{}", mod.name, mod.version);

    auto instance = std::make_unique<ModInstance>(
        mod.name,
        mod.version,
        mod.directory
    );

    instance->mainFile = mod.mainFile;

    if (!instance->Initialize()) {
        return false;
    }

    if (!instance->ExecuteMain()) {
        instance->Shutdown();
        return false;
    }

    loadedMods.push_back(std::move(instance));

    LOG_INFO("[ModManager]: Successfully loaded mod: {}", loadedMods.back()->name);

    return true;
}

void ModManager::Reset()
{
    LOG_INFO("[ModManager]: Resetting loaded mods...");

    // Clear Lua callbacks first while the sol::state instances in loadedMods are still valid
    PlayerCharacter::g_shoutSpellCallbacks.clear();

    loadedMods.clear();

    LOG_INFO("[ModManager]: All mods unloaded.");
}
