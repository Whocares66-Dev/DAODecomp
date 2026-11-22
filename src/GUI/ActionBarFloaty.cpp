#include "../../include/ActionBarFloaty.h"

__declspec(noinline) Floaty::Floaty() throw() { }

__declspec(noinline) void Floaty::Init(bool announce, void* obj, unsigned int id)
{
    unk1C = -1.0f;
    unk10 = (FloatySource*)obj;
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

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class GFxValue {
public:
    enum ValueType { VT_Undefined = 0, VT_Null = 1, VT_Boolean = 2, VT_Number = 3 };
    GFxValue();
    void SetNumber(double v) { Type = VT_Number; Value.NValue = v; }
    void SetBoolean(bool v) { Type = VT_Boolean; Value.BValue = v; }
    ValueType Type;
    union ValueUnion {
        double NValue;
        bool BValue;
    } Value;
};

class GuiMovie {
public:
    void Invoke(const char* method, GFxValue* result, GFxValue* args, int count);
};

namespace GUI {
class ScaleformManager {
public:
    GuiMovie* FindMovie(const std::wstring& name);
};
}

#define V10(n) virtual void vf##n##0(); virtual void vf##n##1(); virtual void vf##n##2(); virtual void vf##n##3(); virtual void vf##n##4(); \
    virtual void vf##n##5(); virtual void vf##n##6(); virtual void vf##n##7(); virtual void vf##n##8(); virtual void vf##n##9();

extern GUI::ScaleformManager* g_scaleformManager;

extern std::wstring g_floatyLayerMovieName;

// From src/GUI/0x00764630_ActionBarFloaty_ActionBarFloaty.cpp
// FUNCTION: 0x00764630
ActionBarFloaty::ActionBarFloaty()
    : Floaty()
{
}

// From src/GUI/0x00764640_ActionBarFloaty_IsKind.cpp
// FUNCTION: 0x00764640
bool ActionBarFloaty::IsKind(int kind)
{
    return kind == 4;
}

// From src/GUI/0x00764AE0_ActionBarFloaty_Init.cpp
// FUNCTION: 0x00764AE0
void ActionBarFloaty::Init(bool announce, void* obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    unk50 = -1.0f;
    unk54 = false;
    if (announce) {
        QueueCreate(3);
    }
}

// From src/GUI/0x00764B20_ActionBarFloaty_Update.cpp
// FUNCTION: 0x00764B20
void ActionBarFloaty::Update(float dt)
{
    Floaty::Update(dt);
    FloatyTarget* p = unk10->GetTarget();
    if (p == 0)
        return;
    GuiMovie* m = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
    if (m == 0)
        return;
    float f = ((FloatyData*)p->GetFloatyData2())->value.GetFloat_0xC();
    bool c = p->GetFloatyData()->flag;
    if (f != unk50 || c != unk54) {
        GFxValue args[3];
        args[0].SetNumber(unk14);
        args[1].SetNumber(f);
        args[2].SetBoolean(p->GetFloatyData()->flag);
        m->Invoke("FloatyLayer.UpdateActionBarFloatyData", 0, args, 3);
    }
    unk54 = c;
    unk50 = f;
}

