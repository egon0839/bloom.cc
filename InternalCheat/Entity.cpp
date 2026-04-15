#include "Includes.h"
#include "Offsets.h"
#include "Memory.h"
#include "Entity.h"
#include "Globals.h"

bool Entity::IsValid() {
    return m_address != 0 && m_health > 0 && m_team > 0 && !m_dormant;
}

bool Entity::IsEnemy() {
    if (!g_Globals.m_localPlayer.IsValid()) return false;
    return m_team != g_Globals.m_localPlayer.GetTeam();
}

bool Entity::IsVisible() {
    return true;
}

bool Entity::IsScoped() {
    return true;
}

int Entity::GetHealth() {
    return m_health;
}

int Entity::GetTeam() {
    return m_team;
}

Vector3 Entity::GetPosition() {
    return m_position;
}

Vector3 Entity::GetEyePosition() {
    return m_eyePosition;
}

Vector3 Entity::GetAimPunch() {
    return m_aimPunch;
}

int Entity::GetID() {
    return m_iID;
}

float Entity::GetDistance(const Vector3& localPos) {
    return m_position.DistTo(localPos);
}

float Entity::GetFOV(const Vector3& localPos, const Vector3& aimAngle, float fov) {
    return 0.f;
}

Entity Entity::GetByIndex(int index) {
    Entity ent;
    ent.m_index = index;
    
    auto clientModule = Memory::GetModuleBase("client.dll");
    if (!clientModule) return ent;
    
    uintptr_t entityList = clientModule + Offsets::Client::dwEntityList;
    uintptr_t controller = Memory::Read<uintptr_t>(entityList + (index * 0x10));
    
    if (!controller) return ent;
    
    ent.m_address = controller;
    ent.m_team = Memory::Read<int>(controller + Offsets::Entity::m_iTeamNum);
    ent.m_health = Memory::Read<int>(controller + Offsets::Entity::m_iHealth);
    ent.m_position = Memory::Read<Vector3>(controller + Offsets::Entity::m_vecOrigin);
    
    return ent;
}

Entity Entity::GetLocalPlayer() {
    Entity ent;
    
    auto clientModule = Memory::GetModuleBase("client.dll");
    if (!clientModule) return ent;
    
    uintptr_t localPlayer = Memory::Read<uintptr_t>(clientModule + Offsets::Client::dwLocalPlayerPawn);
    if (!localPlayer) return ent;
    
    ent.m_address = localPlayer;
    ent.m_team = Memory::Read<int>(localPlayer + Offsets::Entity::m_iTeamNum);
    ent.m_health = Memory::Read<int>(localPlayer + Offsets::Entity::m_iHealth);
    ent.m_position = Memory::Read<Vector3>(localPlayer + Offsets::Entity::m_vecOrigin);
    ent.m_eyePosition = Memory::Read<Vector3>(localPlayer + Offsets::Entity::m_angEyeAngles);
    
    return ent;
}
