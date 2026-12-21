#include "SeptimTexture.h"

#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>

// Header should declare:
//   namespace SeptimTexture {
//       void SetSeptimTexture(std::string_view a_diffusePath); // enable + patch everything loaded now
//       void ClearSeptimTexture();                              // stop patching (3D reverts on next reload)
//       void RegisterEvents();                                  // call once on kDataLoaded
//   }
//
// Design: NOTHING here is a form. No BGSTextureSet, no TESModelTextureSwap edit, no FormIDs.
// We only touch the live NiAVObject / BSLightingShaderProperty of loaded Septim references.
// 3D is rebuilt from the NIF every load and never written to the save, so nothing persists.

namespace SeptimTexture
{

    constexpr RE::FormID kGoldFormID = 0x0000000F;
    constexpr std::string_view kShapeFilter = ""; // e.g. "Coin01:0"; empty = patch every lighting shape

    std::atomic<bool> g_enabled{false};
    std::string g_diffusePath;                      // only touched on the main thread
    RE::NiPointer<RE::BSShaderTextureSet> g_texSet; // NiObject, not a form: safe to hold across loads

    // Newer CommonLib (alandtse/CommonLibVR ng): runtime data has `shaderProperty`
    // Older CommonLibSSE(-NG): runtime data / BSGeometry has `properties[States::kEffect]`
    // Templated so the unused branch is discarded instead of failing to compile.
    template <class RuntimeData>
    RE::NiProperty *GetShaderProperty(RuntimeData &a_rd)
    {
        if constexpr (requires { a_rd.shaderProperty; })
        {
            return a_rd.shaderProperty.get();
        }
        else
        {
            return a_rd.properties[RE::BSGeometry::States::kEffect].get();
        }
    }

    std::string NormalizePath(std::string_view a_path)
    {
        std::string path(a_path);
        std::replace(path.begin(), path.end(), '/', '\\');

        constexpr std::string_view prefix = "textures\\";
        const bool hasPrefix =
            path.size() >= prefix.size() &&
            std::equal(prefix.begin(), prefix.end(), path.begin(),
                       [](char a, char b)
                       { return a == static_cast<char>(std::tolower(static_cast<unsigned char>(b))); });

        return hasPrefix ? path : std::string(prefix) + path;
    }

    // Build a texture set that keeps the original's other slots (normal, glow, env...) and only replaces diffuse
    RE::BSShaderTextureSet *BuildTextureSet(RE::BSTextureSet *a_original)
    {
        auto *set = RE::BSShaderTextureSet::Create();
        if (!set)
        {
            return nullptr;
        }

        if (a_original)
        {
            for (std::uint32_t i = 0; i < RE::BSTextureSet::Texture::kTotal; ++i)
            {
                const auto slot = static_cast<RE::BSTextureSet::Texture>(i);
                const char *path = a_original->GetTexturePath(slot); // VERIFY signature in your fork
                if (path && path[0] != '\0')
                {
                    set->SetTexturePath(slot, path);
                }
            }
        }

        set->SetTexturePath(RE::BSTextureSet::Texture::kDiffuse, g_diffusePath.c_str());
        return set;
    }

    void PatchGeometry(RE::NiAVObject *a_obj)
    {
        if (!a_obj)
        {
            return;
        }

        if (auto *geom = a_obj->AsGeometry())
        {
            const bool nameOk = kShapeFilter.empty() ||
                                (geom->name.c_str() && kShapeFilter == geom->name.c_str());

            auto *shaderProp = netimmerse_cast<RE::BSLightingShaderProperty *>(
                GetShaderProperty(geom->GetGeometryRuntimeData()));

            if (nameOk && shaderProp && shaderProp->material)
            {
                auto *srcMat = static_cast<RE::BSLightingShaderMaterialBase *>(shaderProp->material);
                auto *newMat = static_cast<RE::BSLightingShaderMaterialBase *>(srcMat->Create());
                RE::NiPointer<RE::BSShaderTextureSet> set(BuildTextureSet(srcMat->textureSet.get())); // VERIFY member

                if (newMat && set)
                {
                    newMat->CopyMembers(srcMat);
                    newMat->ClearTextures();
                    newMat->OnLoadTextureSet(0, set.get());

                    shaderProp->SetMaterial(newMat, true); // property keeps its own copy
                    // InitializeShader doesn't exist in this CommonLib; these two virtuals
                    // re-bind the textures/passes for the geometry
                    shaderProp->SetupGeometry(geom);
                    shaderProp->FinishSetupGeometry(geom);
                }

                if (newMat)
                {
                    newMat->~BSLightingShaderMaterialBase();
                    RE::free(newMat);
                }
            }
        }

        if (auto *node = a_obj->AsNode())
        {
            for (auto &child : node->GetChildren())
            {
                PatchGeometry(child.get());
            }
        }
    }

    // Newly loaded refs often have no 3D yet: retry on following frames
    void PatchRefWithRetry(RE::RefHandle a_handle, int a_triesLeft)
    {
        auto ref = RE::TESObjectREFR::LookupByHandle(a_handle);
        if (!ref || !g_enabled)
        {
            return;
        }

        if (auto *root3D = ref->Get3D())
        {
            PatchGeometry(root3D);
            return;
        }

        if (a_triesLeft > 0)
        {
            if (auto *tasks = SKSE::GetTaskInterface())
            {
                tasks->AddTask([a_handle, a_triesLeft]()
                               { PatchRefWithRetry(a_handle, a_triesLeft - 1); });
            }
        }
    }

    // Catches Septims that load later: cell loads, drops, spawns
    class ObjectLoadedSink : public RE::BSTEventSink<RE::TESObjectLoadedEvent>
    {
    public:
        static ObjectLoadedSink *GetSingleton()
        {
            static ObjectLoadedSink singleton;
            return &singleton;
        }

        RE::BSEventNotifyControl ProcessEvent(const RE::TESObjectLoadedEvent *a_event,
                                              RE::BSTEventSource<RE::TESObjectLoadedEvent> *) override
        {
            if (!g_enabled || !a_event || !a_event->loaded)
            {
                return RE::BSEventNotifyControl::kContinue;
            }

            auto *ref = RE::TESForm::LookupByID<RE::TESObjectREFR>(a_event->formID);
            if (!ref || !ref->GetBaseObject() || ref->GetBaseObject()->GetFormID() != kGoldFormID)
            {
                return RE::BSEventNotifyControl::kContinue;
            }

            const auto handle = ref->CreateRefHandle().native_handle();
            if (auto *tasks = SKSE::GetTaskInterface())
            {
                tasks->AddTask([handle]()
                               { PatchRefWithRetry(handle, 10); });
            }

            return RE::BSEventNotifyControl::kContinue;
        }
    };

    RE::ScriptEventSourceHolder *holder = nullptr;
    ObjectLoadedSink *sink = nullptr;

    void RegisterForEvents()
    {
        if (!holder)
        {
            holder = RE::ScriptEventSourceHolder::GetSingleton();
        }

        if (sink)
        {
            holder->RemoveEventSink<RE::TESObjectLoadedEvent>(sink);
            sink = nullptr;
        }

        if (!sink)
        {
            sink = ObjectLoadedSink::GetSingleton();
        }

        holder->AddEventSink<RE::TESObjectLoadedEvent>(sink);
    }

    void SetSeptimTexture(std::string_view a_diffusePath)
    {
        auto *tasks = SKSE::GetTaskInterface();
        if (!tasks || a_diffusePath.empty())
        {
            return;
        }

        tasks->AddTask([path = NormalizePath(a_diffusePath)]()
                       {
            g_diffusePath = path;
            g_enabled = true;

            // Patch Septims that are already in the loaded world
            if (auto *tes = RE::TES::GetSingleton())
            {
                // This CommonLib passes a pointer (std::function<ForEachResult(TESObjectREFR*)>)
                tes->ForEachReference([](RE::TESObjectREFR *a_ref)
                                      {
                    if (a_ref)
                    {
                        if (auto *base = a_ref->GetBaseObject(); base && base->GetFormID() == kGoldFormID)
                        {
                            PatchGeometry(a_ref->Get3D());
                        }
                    }
                    return RE::BSContainer::ForEachResult::kContinue; });
            } });
    }

    void ClearSeptimTexture()
    {
        g_enabled = false; // already-patched 3D reverts the next time it is rebuilt (cell reload / save load)
    }

    void Register(sol::state &lua)
    {
        auto septim = lua.create_table();

        septim.set_function(
            "SetSeptimTexture",
            [](const std::string &a_diffusePath) -> void
            {
                SeptimTexture::SetSeptimTexture(a_diffusePath);
            });

        septim.set_function(
            "ClearSeptimTexture",
            []() -> void
            {
                SeptimTexture::ClearSeptimTexture();
            });

        LOG_INFO("[SeptimTexture]: Registered SeptimTexture bindings.");
    }
}