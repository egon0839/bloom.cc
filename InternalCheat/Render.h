#pragma once
#include <d3d9.h>
#include <windows.h>

struct IDirect3DDevice9;
extern IDirect3DDevice9* g_pDevice;

namespace Render {
    bool Initialize(IDirect3DDevice9* device);
    void Shutdown();
    void PreRender();
    void PostRender();
    void RenderMenu();
    void RenderESP();
    
    // Hooks
    bool HookPresent();
    void UnhookPresent();
    bool HookReset();
    void UnhookReset();
    
    // Window handling
    bool IsMenuOpen();
    void ToggleMenu();
    bool MenuWndProc(void* hwnd, int msg, int wparam, int lparam);
}
