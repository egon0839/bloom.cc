#pragma once
#include <cstddef>
#include <cstdint>

namespace Offsets {
    namespace Client {
        constexpr std::ptrdiff_t dwLocalPlayerPawn = 0x206D9E0;
        constexpr std::ptrdiff_t dwLocalPlayerController = 0x22F8028;
        constexpr std::ptrdiff_t dwEntityList = 0x24B3268;
        constexpr std::ptrdiff_t dwGameEntitySystem = 0x24B3268;
        constexpr std::ptrdiff_t dwGameEntitySystem_highestEntityIndex = 0x20A0;
        constexpr std::ptrdiff_t dwGameRules = 0x2311ED0;
        constexpr std::ptrdiff_t dwGlobalVars = 0x2062540;
        constexpr std::ptrdiff_t dwGlowManager = 0x230ECD8;
        constexpr std::ptrdiff_t dwViewMatrix = 0x2313F10;
        constexpr std::ptrdiff_t dwViewRender = 0x2314328;
        constexpr std::ptrdiff_t dwCSGOInput = 0x231E330;
        constexpr std::ptrdiff_t dwViewAngles = 0x231E9B8;
        constexpr std::ptrdiff_t dwPlantedC4 = 0x231BAB0;
        constexpr std::ptrdiff_t dwWeaponC4 = 0x229D2B0;
        constexpr std::ptrdiff_t dwPrediction = 0x206D8F0;
    }

    namespace Engine {
        constexpr std::ptrdiff_t dwNetworkGameClient = 0x9095D0;
        constexpr std::ptrdiff_t dwNetworkGameClient_localPlayer = 0xF8;
        constexpr std::ptrdiff_t dwNetworkGameClient_signOnState = 0x230;
        constexpr std::ptrdiff_t dwNetworkGameClient_maxClients = 0x240;
        constexpr std::ptrdiff_t dwNetworkGameClient_clientTickCount = 0x378;
        constexpr std::ptrdiff_t dwNetworkGameClient_serverTickCount = 0x24C;
        constexpr std::ptrdiff_t dwBuildNumber = 0x60E514;
        constexpr std::ptrdiff_t dwWindowWidth = 0x90D998;
        constexpr std::ptrdiff_t dwWindowHeight = 0x90D99C;
    }

    namespace Entity {
        constexpr std::ptrdiff_t m_iHealth = 0x354;
        constexpr std::ptrdiff_t m_iTeamNum = 0x3F3;
        constexpr std::ptrdiff_t m_vecOrigin = 0x88;
        constexpr std::ptrdiff_t m_angEyeAngles = 0x3DD0;
        constexpr std::ptrdiff_t m_angEyeAnglesVelocity = 0x3EA0;
        constexpr std::ptrdiff_t m_vecOrigin_old = 0x608;
    }

    constexpr int MAX_CLIENTS = 64;
}