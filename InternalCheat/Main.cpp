#include "Includes.h"
#include "Offsets.h"
#include "Memory.h"
#include "Entity.h"
#include "Globals.h"
#include "Render.h"
#include "Menu.h"
#include "Aimbot.h"
#include "ESP.h"
#include "Triggerbot.h"
#include "Misc.h"

IDirect3DDevice9* g_pDevice = nullptr;
uintptr_t g_pClient = 0;
uintptr_t g_pEngine = 0;
uintptr_t g_pShaderAPI = 0;
HMODULE g_hModule = nullptr;
bool g_bUnload = false;

void RenderThread() {
    while (!g_bUnload) {
        Render::PreRender();
        Render::RenderMenu();
        Render::PostRender();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void FeatureThread() {
    while (!g_bUnload) {
        g_Globals.m_localPlayer = Entity::GetLocalPlayer();
        
        g_Globals.m_players.clear();
        for (int i = 1; i < 64; i++) {
            Entity ent = Entity::GetByIndex(i);
            if (ent.IsValid()) {
                g_Globals.m_players.push_back(ent);
            }
        }
        
        Aimbot::Run();
        ESP::Draw();
        TriggerBot::Run();
        Misc::Run();
        
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

extern "C" __declspec(dllexport) void Startup(HMODULE hModule) {
    g_hModule = hModule;
    
    g_pClient = Memory::GetModuleBase("client.dll");
    g_pEngine = Memory::GetModuleBase("engine2.dll");
    g_pShaderAPI = Memory::GetModuleBase("shaderapi.dll");
    
    if (!g_pClient || !g_pEngine) {
        return;
    }
    
    Render::HookPresent();
    
    std::thread(FeatureThread).detach();
    std::thread(RenderThread).detach();
    
    while (!g_bUnload) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    Render::UnhookPresent();
    FreeLibraryAndExitThread(hModule, 0);
}
