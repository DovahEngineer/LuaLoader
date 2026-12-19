#include "../../pch.h"

#include "PlayerCharacter.h"

#include "../../Utilities/Logger.h"

void PlayerCharacter::Register(sol::state& lua)
{
    // logger::info("Entering PlayerCharacter::Register");

    auto playerCharacter = lua.create_table();

    playerCharacter.set_function(
        "GetLevel",
        []() -> std::uint16_t {
            auto player = RE::PlayerCharacter::GetSingleton();
            return player ? player->GetLevel() : 0;
        }
    );

    playerCharacter.set_function(
        "SetLevel",
        [](std::uint16_t level) {
            std::string command = "player.setlevel " + std::to_string(level);
            RE::Console::ExecuteCommand(command.c_str());
        }
    );

    // Current Health
    playerCharacter.set_function(
        "GetHealth",
        []() -> float {
            auto player = RE::PlayerCharacter::GetSingleton();
            return player ? player->AsActorValueOwner()->GetActorValue(RE::ActorValue::kHealth) : 0.0f;
        }
    );

    // Current Max Health
    playerCharacter.set_function(
        "GetMaxHealth",
        []() -> float {
            auto player = RE::PlayerCharacter::GetSingleton();
            return player ? player->GetActorValue(RE::ActorValue::kHealth) : 0.0f;
        }
    );

    // Current Magicka
    playerCharacter.set_function("GetMagicka", []() -> float {
        auto player = RE::PlayerCharacter::GetSingleton();
        return player ? player->GetActorValue(RE::ActorValue::kMagicka) : 0.0f;
    });

    // Current Stamina
    playerCharacter.set_function("GetStamina", []() -> float {
        auto player = RE::PlayerCharacter::GetSingleton();
        return player ? player->GetActorValue(RE::ActorValue::kStamina) : 0.0f;
    });

    lua["PlayerCharacter"] = playerCharacter;

    logger::info("Registered PlayerCharacter bindings.");
}