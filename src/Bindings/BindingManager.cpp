
#include "pch.h"

#include "P/Player.h"

#include "BindingManager.h"

void BindingManager::Register(sol::state& lua)
{
    Player::Register(lua);

    LOG_INFO("[BindingManager]: PlayerCharacter bindings registered successfully.");
}
