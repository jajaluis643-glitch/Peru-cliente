#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

#include <array>
#include <string>
#include <string_view>

namespace {

constexpr char kModId[] = "peru_client";

struct ModuleSpec {
    const char* id;
    const char* title;
    const char* area;
};

constexpr std::array<ModuleSpec, 20> kModules{{
    {"criticals", "Criticals", "Combate"},
    {"aimassist", "AimAssist", "Combate"},
    {"autoclicker", "AutoClicker", "Combate"},
    {"reach", "Reach", "Combate"},
    {"velocity", "Velocity", "Combate"},
    {"hitbox", "HitBox", "Combate"},
    {"speed", "Speed", "Movimiento"},
    {"sprint", "Sprint", "Movimiento"},
    {"fly", "Fly", "Movimiento"},
    {"noslow", "NoSlow", "Movimiento"},
    {"highjump", "High Jump", "Movimiento"},
    {"esp", "ESP", "Visuales"},
    {"tracers", "Tracers", "Visuales"},
    {"nametags", "NameTags", "Visuales"},
    {"fullbright", "FullBright", "Visuales"},
    {"playerhud", "Player HUD", "Visuales"},
    {"timer", "Timer", "Otros"},
    {"cps", "CPS", "Otros"},
    {"fps", "FPS", "Otros"},
    {"diagnostics", "Diagnóstico", "Otros"},
}};

class PeruClient {
public:
    bool load(pl::mod::ModContext& context) {
        mLogger = &context.logger();
        mLogger->info("PERÚ CLIENT scaffold loaded");

        bool allRegistered = true;
        for (const auto& spec : kModules) {
            const std::string moduleId = std::string("peru.") + spec.id;
            const std::string displayName =
                std::string("[") + spec.area + "] " + spec.title +
                " — NO DISPONIBLE";

            // No internal game hook is claimed or installed here.
            // All entries are forced off to prevent a false active state.
            const bool registered =
                pl::modmenu::ModuleBuilder(moduleId, displayName)
                    .description("NO DISPONIBLE: implementación/verificación pendiente.")
                    .modId(kModId)
                    .defaultEnabled(false)
                    .config("enabled", "Activar", pl::modmenu::ConfigType::Toggle, "false")
                    .onToggle([moduleId](std::string_view, bool enabled) {
                        if (enabled) {
                            pl::modmenu::setModuleEnabled(moduleId, false);
                        }
                    })
                    .registerModule();

            allRegistered = allRegistered && registered;
            if (!registered) {
                mLogger->warn("Module registration failed: {}", moduleId);
            }
        }

        mLoaded = allRegistered;
        return allRegistered;
    }

    bool unload() {
        for (const auto& spec : kModules) {
            const std::string moduleId = std::string("peru.") + spec.id;
            pl::modmenu::unregisterModule(moduleId);
        }
        mLoaded = false;
        if (mLogger) {
            mLogger->info("PERÚ CLIENT scaffold unloaded");
        }
        return true;
    }

private:
    pl::log::Logger* mLogger{};
    bool mLoaded{};
};

} // namespace

PL_REGISTER_MOD(PeruClient, PeruClient{})
