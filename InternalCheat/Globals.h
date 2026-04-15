#pragma once
#include <vector>
#include <cstdint>
#include "Vector.h"
#include "Entity.h"

struct Globals {
    bool m_bInGame = false;
    bool m_bMenuOpen = true;
    int m_screenW = 0;
    int m_screenH = 0;
    Vector3 m_viewAngles;
    float m_viewMatrix[16];
    
    Entity m_localPlayer;
    std::vector<Entity> m_players;
};

inline Globals g_Globals;