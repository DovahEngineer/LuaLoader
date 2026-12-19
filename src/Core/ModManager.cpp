#include "pch.h"

#include <memory>
#include <fstream>
#include <nlohmann/json.hpp>

#include "ModManager.h"
#include "ModInstance.h"
#include "Utilities/Logger.h"

using json = nlohmann::json;

ModManager::ModManager()
{}

void ModManager::LoadMods(const std::filesystem::path& directory)
{

    if (!std::filesystem::exists(directory)) {
        logger::warn("LuaMods directory does not exist: {}", directory.string());
        return;
    }

    logger::info("Scanning Lua mods: {}", directory.string());

    for (const auto& entry : std::filesystem::directory_iterator(directory)) {
        if (!entry.is_directory()) {
            continue;
        }

        LoadMod(entry.path());
    }

    logger::info("Finished loading Lua mods. Loaded: {}", loadedMods.size());
}

bool ModManager::ReadManifest(
    const std::filesystem::path& directory,
    ModInstance& mod)
{
    auto manifestPath = directory / "manifest.json";

    if (!std::filesystem::exists(manifestPath)) {
        logger::error("Missing manifest.json: {}", directory.string());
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
            logger::error("Invalid manifest: {}", manifestPath.string());
            return false;
        }

        if (!data["name"].is_string() ||
            !data["version"].is_string() ||
            !data["main"].is_string()) {
            logger::error("Invalid manifest field types: {}", manifestPath.string());
            return false;
        }

        mod.name = data["name"].get<std::string>();
        mod.version = data["version"].get<std::string>();
        mod.directory = directory;
        mod.mainFile = directory / data["main"].get<std::string>();

        if (!std::filesystem::exists(mod.mainFile)) {
            logger::error("Main Lua file not found: {}", mod.mainFile.string());
            return false;
        }

        return true;
    }
    catch (const std::exception& e) {
        logger::error("Manifest parsing failed: {}", e.what());
        return false;
    }
}

bool ModManager::LoadMod(const std::filesystem::path& directory)
{
    ModInstance mod;

    if (!ReadManifest(directory, mod)) {
        return false;
    }

    logger::info("Loading mod: {} v{}", mod.name, mod.version);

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

    logger::info("Successfully loaded mod: {}", loadedMods.back()->name);

    return true;
}

void ModManager::Reset()
{
    logger::info("Resetting loaded Lua mods...");

    loadedMods.clear();

    logger::info("All Lua mods unloaded.");
}