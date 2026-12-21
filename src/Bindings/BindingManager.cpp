
#include "pch.h"

#include "P/Player.h"
#include "S/SeptimTexture.h"

#include "BindingManager.h"

void BindingManager::Register(sol::state& lua)
{
    Player::Register(lua);
    SeptimTexture::Register(lua);

    LOG_INFO("[BindingManager]: PlayerCharacter bindings registered successfully.");
}
