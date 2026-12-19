
#include "pch.h"

#include "D/Debug.h"
#include "P/PlayerCharacter.h"

#include "BindingManager.h"
#include "Utilities/Logger.h"

namespace
{
}

void BindingManager::Register(sol::state& lua)
{
    logger::info("Registering Debug...");
    Debug::Register(lua);

    logger::info("Registering PlayerCharacter...");
    PlayerCharacter::Register(lua);

    logger::info("Lua bindings registered successfully.");
}
