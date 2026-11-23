#include "../../include/Floaty.h"

#include <vector>

// These batch operations are out of line in the executable.
template<> __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int&);
template<> __declspec(noinline) void std::vector<int>::push_back(const int&);

extern std::vector<unsigned int> g_floatyBatchCreateIDs;

extern std::vector<int> g_floatyBatchCreateSymbolIDs;

extern std::vector<unsigned int> g_floatyBatchDestroyIDs;

extern std::vector<unsigned int> g_floatyBatchShowIDs;

extern std::vector<unsigned int> g_floatyBatchHideIDs;

class FloatyLayer {
public:
    static FloatyLayer* Get();
};

namespace GUI {
class GUIFloatyLayer {
public:
    void WorldToStage(const float* worldPos, float* x, float* y, bool* onScreen);
};
}

class World {
public:
    bool IsRayClear(void* from, void* to, unsigned int mask, float arg4);
};

class CClientExoApp {
public:
    char pad0[0x10c];
    World* unk10C;
    int GetGameMode();
};

namespace Graphics { class ICamera { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void* GetPosition(void*); }; }
class Stub {
public:
    Graphics::ICamera* GetDword_0xC0();
};

extern void* g_graphics;

extern CClientExoApp* g_clientExoApp;



// From src/GUI/0x00764550_Floaty_Floaty.cpp
// FUNCTION: 0x00764550
Floaty::Floaty() : unk28(0)
{
}

// From src/GUI/0x00764570_Floaty_Floaty.cpp
// FUNCTION: 0x00764570
Floaty::~Floaty() throw() {}

// From src/GUI/0x00764580_Floaty_Init.cpp
// FUNCTION: 0x00764580
void Floaty::Init(bool announce, void* obj, unsigned int id)
{
    unk1C = -1.0f;
    unk10 = obj;
    unk14 = id;
    unk18 = false;
    unk20 = false;
    unk21 = false;
    unk22 = false;
    unk24 = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
}

// From src/GUI/0x007647B0_Floaty_QueueCreate.cpp
// FUNCTION: 0x007647B0
void Floaty::QueueCreate(int symbolId)
{
    g_floatyBatchCreateIDs.push_back(unk14);
    g_floatyBatchCreateSymbolIDs.push_back(symbolId);
}

// From src/GUI/0x007647D0_Floaty_QueueDestroy.cpp
// FUNCTION: 0x007647D0
void Floaty::QueueDestroy()
{
    g_floatyBatchDestroyIDs.push_back(unk14);
}

// From src/GUI/0x007647E0_Floaty_Show.cpp
// FUNCTION: 0x007647E0
void Floaty::Show()
{
    unk18 = true;
    g_floatyBatchShowIDs.push_back(unk14);
}

// From src/GUI/0x00764800_Floaty_Hide.cpp
// FUNCTION: 0x00764800
void Floaty::Hide()
{
    unk18 = false;
    g_floatyBatchHideIDs.push_back(unk14);
}

// From src/GUI/0x00764820_Floaty_Update.cpp
// FUNCTION: 0x00764820
void Floaty::Update(float dt)
{
    unk21 = false;
    if (unk1C > 0.0f) {
        float t = unk1C - dt;
        unk1C = t;
        if (t < 0.0f) {
            unk20 = true;
            return;
        }
    }
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (unk22) {
        *(__m128*)&pos = *(__m128*)&unk30;
    } else {
        void* obj = unk10;
        *(__m128*)&pos = *(__m128*)((char*)obj + 0x120);
        typedef float (__thiscall *VF)(void*, int);
        pos.z = (float)(((VF*)(*(int*)obj + 0x1b0))[0](obj, 0) + 0.10000000149011612 + pos.z);
    }
    Vector3 local40;
    local40.x = 0.0f;
    local40.y = 0.0f;
    typedef void* (__thiscall *GF)(void*);
    bool onScreen = false;
    void* obj2 = ((GF)(*(void***)g_graphics)[0x24 / 4])(g_graphics);
    bool bVar3 = false;
    Stub* stub = (Stub*)obj2;
    Graphics::ICamera* piVar4 = stub->GetDword_0xC0();
    if (piVar4 != 0) {
        ((GUI::GUIFloatyLayer*)FloatyLayer::Get())->WorldToStage((const float*)&pos, &local40.x, &local40.y, &onScreen);
        if (onScreen) {
            if (IsKind(1) || IsKind(2)) {
                bVar3 = true;
            } else {
                int iVar5 = *(int*)((char*)unk10 + 0x41c);
                if (iVar5 == 0 || *(int*)(iVar5 + 0x100) == 1) {
                    Math::Vector4f tmp;
                    tmp.x = 0.0f;
                    tmp.y = 0.0f;
                    tmp.z = 0.0f;
                    piVar4->GetPosition(&tmp);
                    World* world = g_clientExoApp->unk10C;
                    if (world != 0 &&
                        world->IsRayClear(&tmp, &pos, 0x3024, 0.0f)) {
                        bVar3 = true;
                    }
                }
            }
        }
    }
    int gm = g_clientExoApp->GetGameMode();
    bool bVar2 = gm == 0 || gm == 1 || gm == 0xc;
    if (onScreen) {
        if (bVar3) {
            if (!bVar2) goto hide;
            if (!unk18) { Show(); goto visible; }
        }
        if (bVar2 && bVar3) goto visible;
    }
hide:
    if (!unk18) return;
    Hide();
visible:
    if (unk18) {
        Math::Vector4f tmp;
        tmp.x = 0.0f;
        tmp.y = 0.0f;
        tmp.z = 0.0f;
        piVar4->GetPosition(&tmp);
        local40.z = Math::Vector4f::Distance(&pos, &tmp);
        if (local40.NotEquals3(&unk40)) {
            unk40 = local40;
            unk21 = true;
        }
    }
}


