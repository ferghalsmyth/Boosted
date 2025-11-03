#include "pch.h"
#include "Boosted.h"

BAKKESMOD_PLUGIN(Boosted, "Boost management plugin", plugin_version, PLUGINTYPE_FREEPLAY)

std::shared_ptr<CVarManagerWrapper> _globalCvarManager;

void Boosted::onLoad()
{
    _globalCvarManager = cvarManager;
    LOG("Plugin loaded!");
    // !! Enable debug logging by setting DEBUG_LOG = true in logging.h !!
    DEBUGLOG("Boosted debug mode enabled");

    // LOG and DEBUGLOG use fmt format strings https://fmt.dev/latest/index.html
    DEBUGLOG("1 = {}, 2 = {}, pi = {}, false != {}", "one", 2, 3.14, true);

    cvarManager->registerNotifier("my_aweseome_notifier", [&](std::vector<std::string> args) {
        LOG("Hello notifier!");
    }, "", 0);

    auto cvar = cvarManager->registerCvar("template_cvar", "hello-cvar", "just a example of a cvar");
    auto cvar2 = cvarManager->registerCvar("template_cvar2", "0", "just a example of a cvar with more settings", true, true, -10, true, 10 );

    cvar.addOnValueChanged([this](std::string cvarName, CVarWrapper newCvar) {
        LOG("the cvar with name: {} changed", cvarName);
        LOG("the new value is: {}", newCvar.getStringValue());
    });

    //cvar2.addOnValueChanged(std::bind(&Boosted::YourPluginMethod, this, _1, _2));

    // enabled decleared in the header
    enabled = std::make_shared<bool>(false);
    cvarManager->registerCvar("boosted_enabled", "0", "Enable the Boosted plugin", true, true, 0, true, 1)
        .bindTo(enabled);

    // Register the drawable for rendering boost amount
    gameWrapper->RegisterDrawable(std::bind(&Boosted::RenderBoost, this, std::placeholders::_1));

    //cvarManager->registerNotifier("NOTIFIER", [this](std::vector<std::string> params){FUNCTION();}, "DESCRIPTION", PERMISSION_ALL);
    //cvarManager->registerCvar("CVAR", "DEFAULTVALUE", "DESCRIPTION", true, true, MINVAL, true, MAXVAL);//.bindTo(CVARVARIABLE);
    //gameWrapper->HookEvent("FUNCTIONNAME", std::bind(&TEMPLATE::FUNCTION, this));
    //gameWrapper->HookEventWithCallerPost<ActorWrapper>("FUNCTIONNAME", std::bind(&Boosted::FUNCTION, this, _1, _2, _3));
    //gameWrapper->RegisterDrawable(bind(&TEMPLATE::Render, this, std::placeholders::_1));


    //gameWrapper->HookEvent("Function TAGame.Ball_TA.Explode", [this](std::string eventName) {
    //	LOG("Your hook got called and the ball went POOF");
    //});
    // You could also use std::bind here
    //gameWrapper->HookEvent("Function TAGame.Ball_TA.Explode", std::bind(&Boosted::YourPluginMethod, this);
}

void Boosted::RenderSettings() 
{
    ImGui::TextUnformatted("Boosted Plugin Settings");
    
    CVarWrapper enableCvar = cvarManager->getCvar("boosted_enabled");
    if (!enableCvar) return;
    
    bool enabled = enableCvar.getBoolValue();
    if (ImGui::Checkbox("Enable plugin", &enabled)) {
        enableCvar.setValue(enabled);
    }
    
    ImGui::Separator();
    
    if (enabled) {
        // Add your settings controls here
        ImGui::TextUnformatted("Plugin is enabled!");
        
        // Example settings
        CVarWrapper cvar = cvarManager->getCvar("template_cvar");
        if (cvar) {
            std::string value = cvar.getStringValue();
            if (ImGui::InputText("Example Setting", &value)) {
                cvar.setValue(value);
            }
        }
    }
}

void Boosted::RenderBoost(CanvasWrapper canvas)
{
    // Only render if plugin is enabled
    if (!*enabled)
        return;

    if (!gameWrapper->IsInGame())
        return;

    CarWrapper car = gameWrapper->GetLocalCar();
    if (car.IsNull())
        return;

    BoostWrapper boost = car.GetBoostComponent();
    if (boost.IsNull())
        return;

    // Get current boost amount and format it
    int boostAmount = static_cast<int>(boost.GetCurrentBoostAmount() * 100);
    std::string boostText = std::to_string(boostAmount);

    // Set position and color for the boost display
    Vector2F pos = {20, 20};  // Position near top-left corner
    canvas.SetPosition(pos);
    canvas.SetColor(255, 255, 255, 255);  // White color
    canvas.DrawString(boostText, 2.0f, 2.0f);  // Scale text by 2x
}
