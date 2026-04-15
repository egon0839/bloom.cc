#pragma once
#include <windows.h>
#include <d3d9.h>
#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <atomic>
#include <thread>
#include <chrono>
#include <memory>
#include <mutex>

struct IDirect3DDevice9;
struct IDirect3DTexture9;

extern IDirect3DDevice9* g_pDevice;
extern uintptr_t g_pClient;
extern uintptr_t g_pEngine;
extern uintptr_t g_pShaderAPI;
extern HMODULE g_hModule;
extern bool g_bUnload;