#include "Includes.h"
#include "Entity.h"
#include "Globals.h"

namespace TriggerBot {
    bool IsPressed(int key) {
        return (GetAsyncKeyState(key) & 0x8000) != 0;
    }

    bool IsCrosshairOnEnemy() {
        if (!g_Globals.m_localPlayer.IsValid())
            return false;

        auto localPos = g_Globals.m_localPlayer.GetPosition();

        for (auto& player : g_Globals.m_players) {
            if (!player.IsValid())
                continue;

            if (!player.IsEnemy())
                continue;

            if (player.GetHealth() <= 0)
                continue;

            auto targetPos = player.GetPosition();
            float dist = localPos.DistTo(targetPos);

            if (dist > 1000.f)
                continue;

            Vector3 screenPos;
            if (targetPos.ToScreen(g_Globals.m_viewMatrix, g_Globals.m_screenW, g_Globals.m_screenH, screenPos)) {
                float centerX = g_Globals.m_screenW / 2.0f;
                float centerY = g_Globals.m_screenH / 2.0f;

                float diffX = std::abs(screenPos.x - centerX);
                float diffY = std::abs(screenPos.y - centerY);

                if (diffX < 30.f && diffY < 30.f && screenPos.z > 0) {
                    return true;
                }
            }
        }

        return false;
    }

    void Run() {
        if (!IsPressed(VK_XBUTTON2))
            return;

        if (!g_Globals.m_localPlayer.IsValid())
            return;

        if (IsCrosshairOnEnemy()) {
            INPUT input = {};
            input.type = INPUT_MOUSE;
            input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
            SendInput(1, &input, sizeof(INPUT));

            Sleep(50);

            input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
            SendInput(1, &input, sizeof(INPUT));
        }
    }
}
