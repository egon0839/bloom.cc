#include "Includes.h"
#include "Offsets.h"
#include "Memory.h"
#include "Entity.h"
#include "Globals.h"

namespace Aimbot {
    bool IsPressed(int key) {
        return (GetAsyncKeyState(key) & 0x8000) != 0;
    }

    Entity GetTarget() {
        if (!g_Globals.m_localPlayer.IsValid())
            return Entity();

        float bestFOV = 999.f;
        Entity bestTarget;

        auto localPos = g_Globals.m_localPlayer.GetPosition();
        auto aimAngle = g_Globals.m_viewAngles;

        for (auto& player : g_Globals.m_players) {
            if (!player.IsValid())
                continue;

            if (player.IsEnemy() && player.GetHealth() > 0) {
                float fov = player.GetFOV(localPos, aimAngle, 10.f);
                if (fov < bestFOV) {
                    bestFOV = fov;
                    bestTarget = player;
                }
            }
        }
        return bestTarget;
    }

    void Run() {
        if (!IsPressed(VK_LBUTTON))
            return;

        Entity target = GetTarget();
        if (!target.IsValid())
            return;

        auto localPos = g_Globals.m_localPlayer.GetPosition();
        auto targetPos = target.GetPosition();

        Vector3 delta = targetPos - localPos;
        float idealYaw = std::atan2(delta.y, delta.x) * 180.f / 3.14159f;
        float idealPitch = -std::atan2(delta.z, delta.Length2D()) * 180.f / 3.14159f;

        float currentYaw = g_Globals.m_viewAngles.y;
        float currentPitch = g_Globals.m_viewAngles.x;

        float smoothYaw = idealYaw + (currentYaw - idealYaw) * 0.2f;
        float smoothPitch = idealPitch + (currentPitch - idealPitch) * 0.2f;

        HMODULE clientModule = GetModuleHandleA("client.dll");
        if (clientModule) {
            uintptr_t viewAnglesAddr = reinterpret_cast<uintptr_t>(clientModule) + Offsets::Client::dwViewAngles;
            Memory::Write<float>(viewAnglesAddr, smoothYaw);
            Memory::Write<float>(viewAnglesAddr + 4, smoothPitch);
        }
    }
}
