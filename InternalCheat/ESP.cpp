#include "Includes.h"
#include "Offsets.h"
#include "Memory.h"
#include "Entity.h"
#include "Globals.h"
#include "Vector.h"

namespace ESP {
    void Draw() {
        if (!g_Globals.m_localPlayer.IsValid())
            return;

        auto localPos = g_Globals.m_localPlayer.GetPosition();

        for (auto& player : g_Globals.m_players) {
            if (!player.IsValid())
                continue;

            if (player.m_dormant)
                continue;

            float dist = localPos.DistTo(player.GetPosition());
        }
    }
}
