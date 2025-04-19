#pragma once
#include <ZfDriver.h>
#include "SDK.h"
#include "math_.h"
#include "dpi.h"

extern GameVector3 ScreenlocationToGame1;
extern std::string GName2;  // 在全局作用域定义变量

class GameA {

public:
    bool bCheatInitialized = false;
    bool bCount = false;
    int pid;
    DWORD64 baseAddress;
    DWORD64 gWorldPtr;
    DWORD64 levelPtr;
    DWORD64 gnameAddress;
    TArray<AActor*> actors;
    DWORD64 gameInstance;
    TArray<ULocalPlayer*> localPlayersArray;
    ULocalPlayer* localPlayer;
    APlayerController* playerController;
    APlayerCameraManager* playerCameraManager;
    float defaultFOV;
    FMinimalViewInfoM minimalViewInfo;
    void InitCheat();
    // ... 其他需要在类中其他地方访问的变量
};
