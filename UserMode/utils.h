#pragma once
#include "driver_com.h"

#include <dwmapi.h>
#include <d3d11.h>
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <cstdint>

#define Assert( _exp ) ((void)0)
#define PI 3.14159265358979323846f

struct Vector3
{
    float x;
    float y;
    float z;

    Vector3() : x(0), y(0), z(0) {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    Vector3 operator-(const Vector3& other) const
    {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    float Dot(const Vector3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    Vector3 operator+(const Vector3& other) const
    {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    bool IsZero() const
    {
        return x == 0.0f && y == 0.0f && z == 0.0f;
    }
};

struct Vector2
{
    float x;
    float y;
    float z;
};

inline bool WriteFloat(uintptr_t address, float value) {

    unsigned char buffer[sizeof(float)];
    std::memcpy(buffer, &value, sizeof(float));

    void* unmanagedPointer = std::malloc(sizeof(float));
    if (!unmanagedPointer)
        return false;

    std::memcpy(unmanagedPointer, buffer, sizeof(float));

    bool result = comDriver::WriteMemory(
        reinterpret_cast<uintptr_t>(unmanagedPointer),
        address,
        sizeof(float)
    );

    std::free(unmanagedPointer);
    return result;
}

inline bool WriteBool(uintptr_t address, bool value) {

    unsigned char buffer[sizeof(bool)];
    std::memcpy(buffer, &value, sizeof(bool));

    void* unmanagedPointer = std::malloc(sizeof(bool));
    if (!unmanagedPointer)
        return false;

    std::memcpy(unmanagedPointer, buffer, sizeof(bool));

    bool result = comDriver::WriteMemory(
        reinterpret_cast<uintptr_t>(unmanagedPointer),
        address,
        sizeof(bool)
    );

    std::free(unmanagedPointer);
    return result;
}

inline uintptr_t ReadUIntPtr(uintptr_t address)
{
    uintptr_t value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read uintptr_t at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadUIntPtr: DeviceIoControl failed");
    }

    return value;
}

inline float ReadFloat(uintptr_t address)
{
    float value = 0.0f;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read float at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadFloat: DeviceIoControl failed");
    }

    return value;
}

inline uint8_t ReadByte(uintptr_t address)
{
    uint8_t value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read byte at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadByte: DeviceIoControl failed");
    }

    return value;
}

inline Vector3 ReadVector3(uintptr_t address)
{
    Vector3 value{ 0.f, 0.f, 0.f };

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(Vector3)
    ))
    {
        std::cerr << "[-] Failed to read Vector3 at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadVector3: DeviceIoControl failed");
    }

    return value;
}

inline int ReadInt(uintptr_t address)
{
    int value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read int at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadInt: DeviceIoControl failed");
    }

    return value;
}

inline uint64_t ReadUInt64(uintptr_t address)
{
    uint64_t value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read uint32_t at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadUInt32: DeviceIoControl failed");
    }

    return value;
}

inline bool ReadBuffer(uintptr_t address, void* buffer, size_t size)
{
    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(buffer),
        size
    ))
    {
        std::cerr << "[-] Failed to read buffer at 0x"
            << std::hex << address
            << " (" << std::dec << size << " bytes)" << std::endl;
        return false;
    }

    return true;
}

inline std::string ReadString(uintptr_t address, size_t size)
{
    if (size == 0)
        return std::string();

    std::vector<char> buffer(size + 1, '\0');

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(buffer.data()),
        size
    ))
    {
        std::cerr << "[-] Failed to read string at 0x"
            << std::hex << address
            << " (" << std::dec << size << " bytes)" << std::endl;

        throw std::runtime_error("ReadString: DeviceIoControl failed");
    }

    return std::string(buffer.data());
}

inline std::string ReadFString(uintptr_t address)
{
    uintptr_t dataPtr = ReadUIntPtr(address);
    if (!dataPtr)
        return std::string();

    int32_t length = ReadInt(address + 0x8);
    if (length <= 0 || length > 256)
        return std::string();

    std::vector<wchar_t> buffer(length + 1, L'\0');
    if (!comDriver::ReadMemory(
        dataPtr,
        reinterpret_cast<uintptr_t>(buffer.data()),
        length * sizeof(wchar_t)
    ))
    {
        std::cerr << "[-] Failed to read FString buffer at 0x"
            << std::hex << dataPtr << std::dec << std::endl;
        return std::string();
    }

    std::wstring wstr(buffer.data());
    std::string result(wstr.begin(), wstr.end());
    return result;
}

inline DWORD GetProcessIdByName(const std::wstring& processName)
{
    DWORD pid = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return 0;

    PROCESSENTRY32W pe;
    pe.dwSize = sizeof(pe);

    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, processName.c_str()) == 0) {
                pid = pe.th32ProcessID;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }

    CloseHandle(snap);
    return pid;
}

inline void LogError(std::string message) {
    std::cerr << "[-] " << message << std::endl;
}

inline void Log(std::string message) {
    std::cerr << "[*] " << message << std::endl;
}

inline void LogSucces(std::string message) {
    std::cerr << "[+] " << message << std::endl;
}

inline int GetID(uintptr_t actor)
{
    return *(int*)(actor + 0x18);
}

inline std::string GetNameFromId(int ID, uintptr_t GNamesAddress) {
    uintptr_t namePtr = ReadUIntPtr(GNamesAddress + int(ID / 0x4000) * 0x8);
    uintptr_t name = ReadUIntPtr(namePtr + 0x8 * int(ID % 0x4000));
    return ReadString(name + 0xC, 64);
}


struct Color
{
    float r, g, b, a;
};

inline void DrawBox(int x, int y, int width, int height, Color color)
{
    ImDrawList* draw = ImGui::GetBackgroundDrawList();

    ImU32 col = ImGui::ColorConvertFloat4ToU32(ImVec4(color.r, color.g, color.b, color.a));

    ImVec2 p1(x, y);
    ImVec2 p2(x + width, y + height);

    draw->AddRect(p1, p2, col, 0.0f, 0, 1.5f);
}

struct vMatrix
{
    vMatrix() {}
    vMatrix(
        float m00, float m01, float m02, float m03,
        float m10, float m11, float m12, float m13,
        float m20, float m21, float m22, float m23)
    {
        m_flMatVal[0][0] = m00;	m_flMatVal[0][1] = m01; m_flMatVal[0][2] = m02; m_flMatVal[0][3] = m03;
        m_flMatVal[1][0] = m10;	m_flMatVal[1][1] = m11; m_flMatVal[1][2] = m12; m_flMatVal[1][3] = m13;
        m_flMatVal[2][0] = m20;	m_flMatVal[2][1] = m21; m_flMatVal[2][2] = m22; m_flMatVal[2][3] = m23;
    }

    float* operator[](int i) { Assert((i >= 0) && (i < 3)); return m_flMatVal[i]; }
    const float* operator[](int i) const { Assert((i >= 0) && (i < 3)); return m_flMatVal[i]; }
    float* Base() { return &m_flMatVal[0][0]; }
    const float* Base() const { return &m_flMatVal[0][0]; }

    float m_flMatVal[3][4];
};

inline vMatrix Matrix(Vector3 rot, Vector3 origin)
{
    origin = Vector3(0, 0, 0);
    float radPitch = (rot.x * float(PI) / 180.f);
    float radYaw = (rot.y * float(PI) / 180.f);
    float radRoll = (rot.z * float(PI) / 180.f);

    float SP = sinf(radPitch);
    float CP = cosf(radPitch);
    float SY = sinf(radYaw);
    float CY = cosf(radYaw);
    float SR = sinf(radRoll);
    float CR = cosf(radRoll);

    vMatrix matrix;
    matrix[0][0] = CP * CY;
    matrix[0][1] = CP * SY;
    matrix[0][2] = SP;
    matrix[0][3] = 0.f;

    matrix[1][0] = SR * SP * CY - CR * SY;
    matrix[1][1] = SR * SP * SY + CR * CY;
    matrix[1][2] = -SR * CP;
    matrix[1][3] = 0.f;

    matrix[2][0] = -(CR * SP * CY + SR * SY);
    matrix[2][1] = CY * SR - CR * SP * SY;
    matrix[2][2] = CR * CP;
    matrix[2][3] = 0.f;

    return matrix;
}

inline bool WorldToScreen(Vector3 world, Vector2* screen, Vector3 camRot, Vector3 camLoc, float camFov) {
    Vector3 Screenlocation = Vector3(0, 0, 0);

    vMatrix tempMatrix = Matrix(camRot, Vector3(0, 0, 0));

    Vector3 vAxisX, vAxisY, vAxisZ;

    vAxisX = Vector3(tempMatrix[0][0], tempMatrix[0][1], tempMatrix[0][2]);
    vAxisY = Vector3(tempMatrix[1][0], tempMatrix[1][1], tempMatrix[1][2]);
    vAxisZ = Vector3(tempMatrix[2][0], tempMatrix[2][1], tempMatrix[2][2]);

    Vector3 vDelta = world - camLoc;
    Vector3 vTransformed = Vector3(vDelta.Dot(vAxisY), vDelta.Dot(vAxisZ), vDelta.Dot(vAxisX));

    if (vTransformed.z < 1.f)
        vTransformed.z = 1.f;

    float ScreenCenterX = ImGui::GetIO().DisplaySize.x / 2;
    float ScreenCenterY = ImGui::GetIO().DisplaySize.y / 2;

    auto tmpFOV = tanf(camFov * (float)PI / 360.f);

    screen->x = ScreenCenterX + vTransformed.x * (ScreenCenterX / tmpFOV) / vTransformed.z;
    screen->y = ScreenCenterY - vTransformed.y * (ScreenCenterX / tanf(camFov * (float)PI / 360.f)) / vTransformed.z;

    return true;
}