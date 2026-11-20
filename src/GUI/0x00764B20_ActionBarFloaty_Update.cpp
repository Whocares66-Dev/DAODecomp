namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class Floaty {
public:
    virtual ~Floaty();
    virtual void Init();
    virtual bool IsKind(int kind) = 0;
    virtual void HasStyle();
    virtual void Update();
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();
    int padF[3];
    void Update(float dt);
};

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

class Stub {
public:
    float GetFloat_0xC();
};

class FloatyData {
public:
    int pad0;
    Stub value;
    int pad8[3];
    bool flag;
};

#define V10(n) virtual void vf##n##0(); virtual void vf##n##1(); virtual void vf##n##2(); virtual void vf##n##3(); virtual void vf##n##4(); \
    virtual void vf##n##5(); virtual void vf##n##6(); virtual void vf##n##7(); virtual void vf##n##8(); virtual void vf##n##9();

class FloatyTarget {
public:
    V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8)
    virtual void vf90(); virtual void vf91(); virtual void vf92();
    virtual FloatyData* GetFloatyData();
    void* GetFloatyData2() { return GetFloatyData(); }
};

class FloatySource {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual FloatyTarget* GetTarget();
};

extern GUI::ScaleformManager* g_scaleformManager;
extern std::wstring g_floatyLayerMovieName;

class ActionBarFloaty : public Floaty {
public:
    ActionBarFloaty();
    virtual void Init();
    virtual bool IsKind(int kind);
    virtual void Update();
    void Update(float dt);
    FloatySource* unk10;
    unsigned int unk14;
    int pad18[0xe];
    float unk50;
    bool unk54;
};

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
