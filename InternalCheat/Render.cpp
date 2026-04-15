#include "Includes.h"
#include "Render.h"

IDirect3DDevice9* g_pDevice = nullptr;

static bool s_menuOpen = true;
static HWND s_gameHwnd = nullptr;
static WNDPROC s_originalWndProc = nullptr;

typedef HRESULT(WINAPI* Present_t)(IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*);
typedef HRESULT(WINAPI* Reset_t)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);

static Present_t oPresent = nullptr;
static Reset_t oReset = nullptr;
static bool s_hooksInitialized = false;
static bool s_renderInitialized = false;

HRESULT WINAPI HookedPresent(IDirect3DDevice9* device, const RECT* pSourceRect, const RECT* pDestRect, HWND hOverrideWindow, const RGNDATA* pDirtyRegion);
HRESULT WINAPI HookedReset(IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* pPresentationParameters);

namespace Render {
    bool Initialize(IDirect3DDevice9* device) {
        g_pDevice = device;
        s_renderInitialized = true;
        return true;
    }
    
    void Shutdown() {
        s_renderInitialized = false;
    }
    
    void PreRender() {
    }
    
    void PostRender() {
    }
    
    void RenderMenu() {
    }
    
    void RenderESP() {
    }
    
    bool HookPresent() {
        if (s_hooksInitialized) return true;
        
        if (!g_pDevice) return false;
        
        void** vtable = *reinterpret_cast<void***>(g_pDevice);
        if (!vtable) return false;
        
        oPresent = reinterpret_cast<Present_t>(vtable[17]);
        oReset = reinterpret_cast<Reset_t>(vtable[16]);
        
        if (oPresent) {
            DWORD oldProtection;
            VirtualProtect(vtable, sizeof(void*) * 2, PAGE_READWRITE, &oldProtection);
            vtable[17] = &HookedPresent;
            vtable[16] = &HookedReset;
            VirtualProtect(vtable, sizeof(void*) * 2, oldProtection, &oldProtection);
            s_hooksInitialized = true;
        }
        
        return s_hooksInitialized;
    }
    
    void UnhookPresent() {
        if (!s_hooksInitialized || !g_pDevice) return;
        
        void** vtable = *reinterpret_cast<void***>(g_pDevice);
        if (vtable) {
            DWORD oldProtection;
            VirtualProtect(vtable, sizeof(void*) * 2, PAGE_READWRITE, &oldProtection);
            vtable[17] = oPresent;
            vtable[16] = oReset;
            VirtualProtect(vtable, sizeof(void*) * 2, oldProtection, &oldProtection);
        }
        
        s_hooksInitialized = false;
    }
    
    bool HookReset() { return true; }
    void UnhookReset() {}
    
    bool IsMenuOpen() { return s_menuOpen; }
    
    void ToggleMenu() { s_menuOpen = !s_menuOpen; }
    
    bool MenuWndProc(void* hwnd, int msg, int wparam, int lparam) {
        if (msg == WM_KEYDOWN && wparam == VK_INSERT) {
            ToggleMenu();
            return true;
        }
        return false;
    }
}

HRESULT WINAPI HookedPresent(IDirect3DDevice9* device, const RECT* pSourceRect, const RECT* pDestRect, HWND hOverrideWindow, const RGNDATA* pDirtyRegion) {
    if (!g_pDevice) {
        g_pDevice = device;
        Render::Initialize(device);
    }
    
    return oPresent(device, pSourceRect, pDestRect, hOverrideWindow, pDirtyRegion);
}

HRESULT WINAPI HookedReset(IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* pPresentationParameters) {
    HRESULT result = oReset(device, pPresentationParameters);
    return result;
}
