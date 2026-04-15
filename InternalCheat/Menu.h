#pragma once
#include "Includes.h"

extern bool g_MenuOpen;

namespace Menu {
    void Initialize();
    void Render();
    
    void DrawWatermark();
    
    void RenderAimbotTab();
    void RenderRCSTab();
    void RenderTriggerTab();
    void RenderESPTab();
    void RenderMiscTab();
    void RenderConfigTab();
}
