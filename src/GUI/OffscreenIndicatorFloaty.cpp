#include "../../include/OffscreenIndicatorFloaty.h"

__declspec(noinline) Floaty::Floaty() { }

#include <vector>
namespace std {
template<> void vector<void*>::push_back(void* const&);
template<> void vector<int*>::push_back(int* const&);
template<> void vector<unsigned int>::push_back(const unsigned int&);
}

extern std::vector<void*> g_floatyBatchCreateIDs;

extern std::vector<int*> g_floatyBatchCreateSymbolIDs;

__declspec(noinline) void Floaty::Init(bool announce, void* obj, unsigned int id)
{
    unk1C = -1.0f;
    unk10 = static_cast<FloatyTarget*>(obj);
    unk14 = id;
    unk18 = false;
    unk20 = false;
    unk21 = false;
    unk22 = false;
    unk24 = 0;
    ClearUnk40();
}

__declspec(noinline) void Floaty::QueueCreate(int symbolId)
{
    g_floatyBatchCreateIDs.push_back(reinterpret_cast<void* const&>(unk14));
    g_floatyBatchCreateSymbolIDs.push_back(reinterpret_cast<int* const&>(symbolId));
}

class CameraControllerExplore {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual bool IsTacticalCamera();
};

class GameModeController {
public:
    char pad0[0x60];
    CameraControllerExplore* cameraController;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;



extern std::vector<void*> g_floatyBatchUpdateOffscreenIDs;

extern std::vector<unsigned int> g_floatyBatchUpdateOffscreenTypes;

extern std::vector<unsigned int> g_floatyBatchUpdateOffscreenXs;

extern std::vector<unsigned int> g_floatyBatchUpdateOffscreenYs;

// From src/GUI/0x00764650_OffscreenIndicatorFloaty_OffscreenIndicatorFloaty.cpp
// FUNCTION: 0x00764650
OffscreenIndicatorFloaty::OffscreenIndicatorFloaty() : Floaty()
{
}

// From src/GUI/0x00764660_OffscreenIndicatorFloaty_IsKind.cpp
// FUNCTION: 0x00764660
bool OffscreenIndicatorFloaty::IsKind(int kind)
{
    return kind == 5;
}

// From src/GUI/0x00764760_OffscreenIndicatorFloaty_OnSignalDamage.cpp
// FUNCTION: 0x00764760
void OffscreenIndicatorFloaty::OnSignalDamage(void* creature)
{
    static float s_damageHighlightSeconds = 2.0f;
    Stub* s = reinterpret_cast<Stub*>((char*)creature + 0x4e8);
    char cVar1 = s->GetByte_0xC();
    if (cVar1 != 0) {
        this->countdown1C = s_damageHighlightSeconds;
    }
}

// From src/GUI/0x00764C30_OffscreenIndicatorFloaty_Init.cpp
// FUNCTION: 0x00764C30
void OffscreenIndicatorFloaty::Init(bool announce, void* obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    unk50 = 0;
    unk54 = 0;
    if (announce) {
        Floaty::QueueCreate(4);
    }
}

// From src/GUI/0x00765210_OffscreenIndicatorFloaty_Update.cpp
// FUNCTION: 0x00765210
void OffscreenIndicatorFloaty::Update(float dt)
{
    float zero = 0.0f;
    if (countdown1C > zero) {
        dt = countdown1C - dt;
        countdown1C = dt;
        if (dt < 0.0f) {
            unk20 = 1;
            return;
        }
    }
    CCObject* obj = unk10->vf10();
    if (obj == 0) {
        return;
    }
    *(int*)&dt = 0;
    int a0 = 0;
    obj->GetOffscreenIndicatorPosition((int*)&dt, &a0);
    int gameMode = g_clientExoApp->GetGameMode();
    char cVar1 = reinterpret_cast<Stub*>(reinterpret_cast<char*>(obj) + 0x4F8)->GetByte_0xC();
    int a1;
    bool show;
    if (cVar1 != 0) {
        a1 = 0;
        show = gameMode == 1 && g_clientExoApp->gameModeController->cameraController->IsTacticalCamera();
    } else {
        show = gameMode == 1;
        a1 = 1;
    }
    if (show) goto LAB_show;
    if (unk18 == 1) {
        Hide();
    }
    return;
LAB_show:
    if (unk18 == 0) {
        Show();
    }
    if (*(int*)&dt == unk50 && a0 == unk54) {
        return;
    }
    unk54 = a0;
    unk50 = *(int*)&dt;
    g_floatyBatchUpdateOffscreenIDs.push_back(reinterpret_cast<void* const&>(unk14));
    g_floatyBatchUpdateOffscreenTypes.push_back(*(unsigned int*)&a1);
    g_floatyBatchUpdateOffscreenXs.push_back(*(unsigned int*)&dt);
    g_floatyBatchUpdateOffscreenYs.push_back(*(unsigned int*)&a0);
}

