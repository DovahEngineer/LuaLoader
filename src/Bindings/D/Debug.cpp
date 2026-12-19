#include "../../pch.h"

#include <string>

#include "Debug.h"

void ShowNotification(const char* a_message)
{
    auto uiQueue = RE::UIMessageQueue::GetSingleton();
    auto intStr = RE::InterfaceStrings::GetSingleton();

    if (uiQueue && intStr) {
        auto hudData = uiQueue->CreateUIMessageData(intStr->hudData);
        
        if (auto data = static_cast<RE::HUDData*>(hudData)) {
            data->type = RE::HUD_MESSAGE_TYPE::kDragonSoulAbsorbed;
            data->text = a_message;
            uiQueue->AddMessage(intStr->hudMenu, RE::UI_MESSAGE_TYPE::kUpdate, data);
        }
    }
}

void Debug::Register(sol::state& lua)
{
    auto debug = lua.create_table();

    debug.set_function(
        "Notification",
        &Debug::Notification
    );

    lua["Debug"] = debug;
}

void Debug::Notification(const std::string& message)
{
    auto taskInterface = SKSE::GetTaskInterface();

    taskInterface->AddTask([message]() {
        // RE::DebugMessageBox(message.c_str());
        ShowNotification(message.c_str());
    });
}