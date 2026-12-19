#include "ModInstance.h"

#include "Bindings/BindingManager.h"
#include "Utilities/Logger.h"

ModInstance::ModInstance() { }

ModInstance::ModInstance(
    std::string modName,
    std::string modVersion,
    const std::filesystem::path& modDirectory
)
    : name(std::move(modName)), version(std::move(modVersion)),
      directory(modDirectory)
{}

bool ModInstance::Initialize()
{
    if (initialized) {
        return true;
    }

    try {
        lua = std::make_unique<sol::state>();

        lua->open_libraries(
            sol::lib::base,
            sol::lib::package,
            sol::lib::coroutine,
            sol::lib::string,
            sol::lib::os,
            sol::lib::math,
            sol::lib::table,
            sol::lib::debug,
            sol::lib::utf8
        );

        BindingManager::Register(*lua);

        initialized = true;

        logger::info("Initialized Lua state for mod: {}", name);

        return true;
    }
    catch (const std::exception& e) {
        logger::error(
            "Failed to initialize Lua state for mod '{}': {}",
            name,
            e.what()
        );

        lua.reset();
        initialized = false;

        return false;
    }
}

bool ModInstance::ExecuteMain()
{
    if (!initialized || !lua) {
        logger::error(
            "Cannot execute mod '{}': Lua state is not initialized.",
            name
        );

        return false;
    }

    const auto mainFile = directory / this->mainFile;

    if (!std::filesystem::exists(mainFile)) {
        logger::error(
            "Main script not found for mod '{}': {}",
            name,
            mainFile.string()
        );

        return false;
    }

    try {
        sol::protected_function_result result =
            lua->safe_script_file(
                mainFile.string(),
                &sol::script_pass_on_error
            );

        if (!result.valid()) {
            sol::error error = result;

            logger::error(
                "Lua error in mod '{}': {}",
                name,
                error.what()
            );

            return false;
        }

        logger::info("Successfully executed mod: {}", name);

        return true;
    }
    catch (const std::exception& e) {
        logger::error(
            "Exception executing mod '{}': {}",
            name,
            e.what()
        );

        return false;
    }
}

void ModInstance::Shutdown()
{
    if (!initialized && !lua) {
        return;
    }

    lua.reset();
    initialized = false;

    logger::info("Shutdown Lua state for mod: {}", name);
}

const std::string& ModInstance::GetName() const
{
    return name;
}

sol::state& ModInstance::GetLuaState()
{
    if (!lua || !initialized) {
        throw std::runtime_error(
            "Lua state is not initialized for mod: " + name
        );
    }

    return *lua;
}
