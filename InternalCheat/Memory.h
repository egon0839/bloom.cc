#pragma once
#include <windows.h>
#include <cstdint>
#include <string>
#include <memory>

class Memory {
public:
    template<typename T>
    static T Read(uintptr_t address) {
        T value{};
        memcpy(&value, reinterpret_cast<const void*>(address), sizeof(T));
        return value;
    }

    template<typename T>
    static T Read(uintptr_t address, uint32_t offset) {
        return Read<T>(address + offset);
    }

    template<typename T>
    static bool Read(uintptr_t address, T& outValue) {
        if (!IsValidAddress(address)) return false;
        outValue = Read<T>(address);
        return true;
    }

    template<typename T>
    static bool Read(uintptr_t address, uint32_t offset, T& outValue) {
        return Read<T>(address + offset, outValue);
    }

    template<typename T>
    static void Write(uintptr_t address, const T& value) {
        memcpy(reinterpret_cast<void*>(address), &value, sizeof(T));
    }

    template<typename T>
    static void Write(uintptr_t address, uint32_t offset, const T& value) {
        Write<T>(address + offset, value);
    }

    static uintptr_t GetModuleBase(const std::string& moduleName);
    static uintptr_t GetModuleExport(uintptr_t moduleBase, const std::string& exportName);

    static bool IsValidAddress(uintptr_t address);

    static uintptr_t FollowPointer(uintptr_t base, const std::initializer_list<uint32_t>& offsets);
};

inline uintptr_t Memory::GetModuleBase(const std::string& moduleName) {
    return reinterpret_cast<uintptr_t>(GetModuleHandleA(moduleName.c_str()));
}

inline uintptr_t Memory::GetModuleExport(uintptr_t moduleBase, const std::string& exportName) {
    if (!moduleBase) return 0;
    return reinterpret_cast<uintptr_t>(GetProcAddress(reinterpret_cast<HMODULE>(moduleBase), exportName.c_str()));
}

inline bool Memory::IsValidAddress(uintptr_t address) {
    return address > 0x10000;
}

inline uintptr_t Memory::FollowPointer(uintptr_t base, const std::initializer_list<uint32_t>& offsets) {
    uintptr_t current = base;
    for (auto offset : offsets) {
        if (!IsValidAddress(current)) return 0;
        current = Read<uintptr_t>(current + offset);
    }
    return current;
}