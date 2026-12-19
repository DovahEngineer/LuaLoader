
#include "pch.h"

#include "D/Debug.h"
#include "P/PlayerCharacter.h"

#include "BindingManager.h"
#include "Utilities/Logger.h"

void BindingManager::Register(sol::state& lua)
{
    PlayerCharacter::Register(lua);

    LOG_INFO("[BindingManager]: PlayerCharacter bindings registered successfully.");
}
