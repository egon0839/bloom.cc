#include "Includes.h"
#include "Memory.h"
#include "Entity.h"
#include "Globals.h"

namespace Misc {
    void Bhop() {
        if (!g_Globals.m_localPlayer.IsValid())
            return;

        if ((GetAsyncKeyState(VK_SPACE) & 0x8000) == 0)
            return;

        auto groundEntity = Memory::Read<uintptr_t>(g_Globals.m_localPlayer.m_address + Offsets::Entity::m_vecOrigin);
        if (groundEntity) {
            auto gameModule = Memory::GetModuleBase("client.dll");
            if (gameModule) {
                auto forceJump = Memory::Read<uintptr_t>(gameModule + Offsets::Client::dwLocalPlayerPawn);
                if (forceJump) {
                    int jumpValue = 5;
                    Memory::Write<int>(forceJump, jumpValue);
                }
            }
        }
    }

    void Radar() {
        if (!g_Globals.m_localPlayer.IsValid())
            return;

        for (auto& player : g_Globals.m_players) {
            if (!player.IsValid())
                continue;

            Memory::Write<bool>(player.m_address + Offsets::Entity::m_iHealth, true);
        }
    }

    void FOV(float fov) {
        if (!g_Globals.m_localPlayer.IsValid())
            return;

        auto viewModel = Memory::Read<uintptr_t>(g_Globals.m_localPlayer.m_address + Offsets::Entity::m_vecOrigin);
        if (viewModel) {
            Memory::Write<float>(viewModel + Offsets::Entity::m_vecOrigin, fov);
        }
    }

    void ThirdPerson() {
        if (!g_Globals.m_localPlayer.IsValid())
            return;

        auto cameraOffset = Offsets::Entity::m_iTeamNum;
        int mode = Memory::Read<int>(g_Globals.m_localPlayer.m_address + cameraOffset);

        if (mode == 0 || mode == 1) {
            Memory::Write<int>(g_Globals.m_localPlayer.m_address + cameraOffset, 1);
        } else {
            Memory::Write<int>(g_Globals.m_localPlayer.m_address + cameraOffset, 0);
        }
    }

    void Run() {
        Bhop();
    }
}
