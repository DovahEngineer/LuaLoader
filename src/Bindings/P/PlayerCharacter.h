#pragma once

#include "../../pch.h"

#include <sol/sol.hpp>
#include <MinHook.h>

class PlayerCharacter
{
public:
    static void Register(sol::state& lua);

    static void PlayShortMagicSound();

    // Global/singleton storage for our runtime shout's 3 word spell FormIDs -> Lua callback
    static inline std::unordered_map<RE::FormID, sol::protected_function> g_shoutSpellCallbacks;

    // Event sink that catches when the player casts any spell or shout word
    class SpellCastEventSink : public RE::BSTEventSink<RE::TESSpellCastEvent>
    {
    public:
        static SpellCastEventSink* GetSingleton()
        {
            static SpellCastEventSink singleton;
            return &singleton;
        }

        RE::BSEventNotifyControl ProcessEvent(
            const RE::TESSpellCastEvent* a_event,
            RE::BSTEventSource<RE::TESSpellCastEvent>*) override
        {
            if (!a_event || !a_event->object || !a_event->object->IsPlayerRef()) {
                return RE::BSEventNotifyControl::kContinue;
            }

            auto it = g_shoutSpellCallbacks.find(a_event->spell);
            if (it != g_shoutSpellCallbacks.end() && it->second.valid()) {
                auto callback = it->second; // copy sol::protected_function
                auto spellID = a_event->spell;
                
                LOG_INFO("SpellCastEventSink: Custom shout cast (Spell FormID {:08X})", a_event->spell);
                
                SKSE::GetTaskInterface()->AddTask([callback, spellID]() {
                    if (callback.valid()) {
                        auto result = callback();
                        if (!result.valid()) {
                            sol::error err = result;
                            LOG_ERROR("Lua shout callback error (FormID {:08X}): {}", spellID, err.what());
                        }
                    }

                    PlayShortMagicSound();
                });
            }

            return RE::BSEventNotifyControl::kContinue;
        }
    };
};