#pragma once

#include <sol/sol.hpp>

class Debug
{
public:
    static void Register(sol::state& lua);

private:
    static void Notification(const std::string& message);
};