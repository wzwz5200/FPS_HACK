#include "hack.h"

#include <iostream>
#include "ImGui/imgui.h"
#include <unordered_map>





#pragma pack(push, 1)
struct FNameEntry {
    uint16_t bIsWide : 1;
    uint16_t LoweraseProbeHash : 5;
    uint16_t Len : 10;
    union {
        char AnsiName[1024];
        wchar_t WideName[1024];
    };
};
#pragma pack(pop)

std::string GName2;  // 在全局作用域定义变量
GameVector3 ScreenlocationToGame1;
std::string GetActorName(DWORD pid, uintptr_t gnameAddress, uint32_t id) {
    uint32_t Block = id >> 16;
    uint32_t Offset = id & 65535;

    // 读取 GName 数组中的指针
    DWORD64 nameBlockAddress = 0;
    ZfDriver::ReadLong(pid, gnameAddress + (2 + Block) * sizeof(DWORD64), (LONGLONG*)&nameBlockAddress);
    if (!nameBlockAddress) return "Invalid Block";

    // 计算 FNameEntry 的地址
    DWORD64 entryAddress = nameBlockAddress + 2 * Offset;

    // 读取 FNameEntry
    FNameEntry entry;
    ZfDriver::ReadBytes(pid, entryAddress, sizeof(FNameEntry), (BYTE*)&entry);
    if (entry.Len <= 0 || entry.Len >= 1024) return "Invalid Length";

    // 读取字符串
    char nameBuffer[1024] = { 0 };
    if (!ZfDriver::ReadBytes(pid, entryAddress + sizeof(uint16_t), entry.Len, (BYTE*)nameBuffer)) {
        return "Read Failed";
    }

    return std::string(nameBuffer, entry.Len);
}


bool bCheatInitialized = false;


void GameA::InitCheat() {
    static int firstBPPGIndex = -1;
    static int updateCounter = 0;
    const int UPDATE_INTERVAL = 20;

    if (!bCheatInitialized) {
        pid = ZfDriver::GetProcessId(L"POLYGON-Win64-Shipping.exe");
        std::cout << "T";
        bCheatInitialized = true;
    }
    baseAddress = ZfDriver::GetModuleBase(pid, L"POLYGON-Win64-Shipping.exe");
    gWorldPtr = 0;
    ZfDriver::ReadLong(pid, baseAddress + 0x8279F20, (LONGLONG*)&gWorldPtr);


    levelPtr = 0;
    ZfDriver::ReadLong(pid, gWorldPtr + 0x30, (LONGLONG*)&levelPtr);
    gnameAddress = baseAddress + 0x807A100;
    ZfDriver::ReadBytes(pid, levelPtr + 0x98, sizeof(actors), (BYTE*)&actors);

    ZfDriver::ReadLong(pid, gWorldPtr + offsetof(UWorld, OwningGameInstance), (LONGLONG*)&gameInstance);
    ZfDriver::ReadBytes(pid, gameInstance + offsetof(UGameInstance, LocalPlayers), sizeof(localPlayersArray), (BYTE*)&localPlayersArray);

    // 读取相机信息
    ULocalPlayer* localPlayer = nullptr;
    ZfDriver::ReadLong(pid, (DWORD64)localPlayersArray.Data, (LONGLONG*)&localPlayer);

    APlayerController* playerController = nullptr;
    ZfDriver::ReadLong(pid, (DWORD64)localPlayer + 0x30, (LONGLONG*)&playerController);

    APlayerCameraManager* playerCameraManager = nullptr;
    ZfDriver::ReadLong(pid, (DWORD64)playerController + 0x0348, (LONGLONG*)&playerCameraManager);

    float defaultFOV = 0.0f;
    ZfDriver::ReadFloat(pid, (DWORD64)playerCameraManager + 0x02A8, &defaultFOV);

    FMinimalViewInfoM minimalViewInfo;
    ZfDriver::ReadBytes(pid, (DWORD64)playerCameraManager + 0x22B0 + 0x10, sizeof(minimalViewInfo), (BYTE*)&minimalViewInfo);

    std::unordered_map<int, std::string> nameCache;
    Vector3 Screenlocation;

    // 定期检查和更新索引
    if (++updateCounter >= UPDATE_INTERVAL) {
        updateCounter = 0;

        // 验证当前索引是否有效
        if (firstBPPGIndex != -1) {
            DWORD64 actorPtr = 0;
            ZfDriver::ReadLong(pid, (DWORD64)actors.Data + firstBPPGIndex * sizeof(DWORD64), (LONGLONG*)&actorPtr);
            if (actorPtr != 0) {
                FName name;
                ZfDriver::ReadBytes(pid, actorPtr + 0x18, sizeof(FName), (BYTE*)&name);
                std::string currentName = GetActorName(pid, gnameAddress, name.ComparisonIndex);

                if (currentName.find(u8"BP_PG") == std::string::npos) {
                    firstBPPGIndex = -1;
                }
            }
            else {
                firstBPPGIndex = -1;
            }
        }

        // 如果索引无效，重新查找
        if (firstBPPGIndex == -1) {
            for (int i = 0; i < actors.Count; i++) {
                DWORD64 actorPtr = 0;
                ZfDriver::ReadLong(pid, (DWORD64)actors.Data + i * sizeof(DWORD64), (LONGLONG*)&actorPtr);
                if (actorPtr == 0) continue;

                FName name;
                ZfDriver::ReadBytes(pid, actorPtr + 0x18, sizeof(FName), (BYTE*)&name);
                GName2 = GetActorName(pid, gnameAddress, name.ComparisonIndex);

                if (GName2.find(u8"BP_PG") != std::string::npos) {
                    firstBPPGIndex = i;
                    break;
                }
            }
        }
    }

    // 处理实体
    if (firstBPPGIndex != -1) {
        for (int i = firstBPPGIndex; i < actors.Count; i++) {
            DWORD64 actorPtr = 0;
            ZfDriver::ReadLong(pid, (DWORD64)actors.Data + i * sizeof(DWORD64), (LONGLONG*)&actorPtr);
            if (actorPtr == 0) continue;

            FName name;
            ZfDriver::ReadBytes(pid, actorPtr + 0x18, sizeof(FName), (BYTE*)&name);
            GName2 = GetActorName(pid, gnameAddress, name.ComparisonIndex);

            if (GName2.find(u8"BP_PG") == std::string::npos) continue;

            DWORD64 root = 0;
            ZfDriver::ReadLong(pid, actorPtr + 0x0198, (LONGLONG*)&root);
            if (root == 0) continue;

            Vector3 location;
            ZfDriver::ReadBytes(pid, root + 0x128, sizeof(Vector3), (BYTE*)&location);

            Screenlocation = WorldToScreen(minimalViewInfo, location);
            ScreenlocationToGame1 = GameVector3(Screenlocation.x, Screenlocation.y, Screenlocation.z);

            ImDrawList* drawList = ImGui::GetForegroundDrawList();
            drawList->AddText(ImVec2(ScreenlocationToGame1.x, ScreenlocationToGame1.y),
                IM_COL32(255, 0, 0, 255), GName2.data());

          //  std::cout << GName2 << ": " << i << std::endl;
        }
    }
}