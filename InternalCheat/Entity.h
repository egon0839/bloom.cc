#pragma once
#include "Includes.h"
#include "Offsets.h"
#include "Memory.h"
#include "Vector.h"

class Entity {
public:
    uintptr_t m_address = 0;
    int m_index = 0;
    int m_team = 0;
    int m_health = 0;
    bool m_alive = false;
    bool m_dormant = false;
    Vector3 m_position;
    Vector3 m_eyePosition;
    Vector3 m_aimPunch;
    Vector3 m_viewAngle;
    int m_iID = 0;
    int m_nHitboxSet = 0;
    float m_flFlashDuration = 0;
    bool m_bSpottedByMask = false;
    int m_compilation = 0;
    
    bool IsValid();
    bool IsEnemy();
    bool IsVisible();
    bool IsScoped();
    int GetHealth();
    int GetTeam();
    Vector3 GetPosition();
    Vector3 GetEyePosition();
    Vector3 GetAimPunch();
    int GetID();
    float GetDistance(const Vector3& localPos);
    float GetFOV(const Vector3& localPos, const Vector3& aimAngle, float fov);
    
    static Entity GetByIndex(int index);
    static Entity GetLocalPlayer();
};