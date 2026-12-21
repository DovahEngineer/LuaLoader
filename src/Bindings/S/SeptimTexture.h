#pragma once

#include "../../pch.h"

namespace SeptimTexture {
    void Register(sol::state &lua);
    
    void SetSeptimTexture(std::string_view a_diffusePath); // enable + patch everything loaded now
    void ClearSeptimTexture();                              // stop patching (3D reverts on next reload)
    void RegisterForEvents();                                  // call once on kDataLoaded
}
