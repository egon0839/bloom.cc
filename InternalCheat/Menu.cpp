#include "Includes.h"
#include "Menu.h"
#include "Render.h"
#include "Globals.h"

bool g_MenuOpen = true;

namespace Menu {
    void Initialize() {
    }
    
    void Render() {
        if (!Render::IsMenuOpen()) return;
        
        DrawWatermark();
    }
    
    void DrawWatermark() {
    }
    
    void RenderAimbotTab() {
    }
    
    void RenderRCSTab() {
    }
    
    void RenderTriggerTab() {
    }
    
    void RenderESPTab() {
    }
    
    void RenderMiscTab() {
    }
    
    void RenderConfigTab() {
    }
}
