#include <windows.h>
#include "CharGenUpdateBeardMessage.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t* s);
    wstring(const char* s);
    ~wstring();
    void* append(const wchar_t* ptr);
    void FUN_004C3700(long value);
};
template<class T> class vector {
public:
    int pad[4];
    vector(int alloc);
    void _Tidy() throw();
    ~vector();
};
}

namespace ECBase {
struct ECString {
    int pad[1];
    bool EqualsNoCase(ECString* other);
};
template<class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T* At(unsigned i) { if(i < size()) return &checked(i); return &s_default; }
};
}

struct unk_ptr;

namespace GUI { class AppearanceSliderGroup; template<class T> class AppearanceSlider; }

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookup {};

template<class T, class L, class S, class N>
class Attribute {
public:
    int pad[8];
    T* Get();
};
template<class T> class Attribute<T, NoMemberLookup, InternalStorage, ObserverNotification> {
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(T value);
    T* Get();
    int unk4, unk8, unkC;
};
template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
};
template<>
class Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    ECBase::ECDynArray<GUI::AppearanceSliderGroup*>* GetAddress_0xC();
};
template<>
class Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    ECBase::ECDynArray<unk_ptr>* GetAddress_0xC();
};
class TokenStringObserver {
public:
    int pad0[17];
    void Refresh();
};
class TokenStringNotifier : public TokenStringObserver {
public:
    int unk44, unk48;
    TokenStringNotifier(void* path, void* arg2, void* arg3);
};
}

namespace GUI {
class AppearanceSliderGroup {
public:
    char pad0[0x8c];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sub8c;
};
}
class C2DASource {
public:
    virtual ~C2DASource();
    virtual bool IsLoaded() = 0;
    virtual bool Load() = 0;
    virtual bool Reset() = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual int vf14() = 0;
    virtual int FindColumn(unsigned int columnHash) = 0;
    virtual int FindRow(int rowId) = 0;
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* out) = 0;
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash, float* out) = 0;
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int* out) = 0;
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out) = 0;
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, void* out) = 0;
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float* out) = 0;
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int* out) = 0;
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out) = 0;
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out) = 0;
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out) = 0;
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out) = 0;
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out) = 0;
    virtual bool GetCellTypeByRowId(int rowId, unsigned int columnHash, int* out) = 0;
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out) = 0;
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class CAppearance {
public:
    void ResetHead();
};

class AppearanceData { public: char pad[0x58]; float a,b,c,d,e; SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> f; float g; };
class CCObject;
class CCModelObject {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
};

class CCObject {
public:
    CCModelObject* GetModelObject();
    char pad0[0x598];
    struct { AppearanceData** GetAddress_0xC(); } attr598;
    char pad59c[0x7b0-0x599];
    CAppearance* appearance7b0;
    unsigned char flag7b4;
};

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x58 / 4];
    CCObject* creature58;
    SmartData::Attribute<CCObject, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr5c;
    void ClearPlayerCharMorph();
    void LoadHeadPreset(float preset, bool refresh, bool queue);
    void UpdateCharGenScreenshot();
    void BuildSliderEntries(std::vector<struct SliderEntry>* out);
    void SetDummy();
};
}

class CCCreature : public CCObject {
public:
    void SetIsPlayerCharacter(unsigned char isPlayerCharacter);
    bool UpdatePortrait();
};

struct AppearanceData;

namespace GUI {
class IUnk150;
class IPaperdollLister {
public:
    virtual ~IPaperdollLister() {}
    virtual void OnPaperdollChanged() = 0;
};
class GUIScene {
public:
    char pad[0x58];
};
class GUICharGenBase : public GUIScene {
public:
    int unkC0;
};
class GUICharGen {
public:
    char pad0[0xe8];
    void AddAppearanceSlider(int sliderId, int group, void* sliderDefs);
    bool HandleMessage_CharGenStartAppearanceSceneMessage(int* msg);
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrE8;
    GUI::GUIPaperdoll* paperdoll110;
    int unk114;
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr118;
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSlider<float>*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr134;
    SmartData::TokenStringObserver* unk150;
};
}

// FUNCTION: 0x00739D20
bool GUI::GUICharGen::HandleMessage_CharGenStartAppearanceSceneMessage(int* msg)
{
    attr134.GetAddress_0xC()->DestroyAll(0);
    ECBase::ECDynArray<AppearanceSliderGroup*>* groups = attr118.GetAddress_0xC();
    AppearanceSliderGroup** slot = groups->At(5);
    (*slot)->sub8c.Set(true);
    slot = groups->At(6);
    (*slot)->sub8c.Set(true);

    GUIPaperdoll* pd = paperdoll110;
    unk114 = -1;
    if (pd != 0 && pd->attr5c.Get() != 0) {
        if (pd->creature58 != 0) {
            pd->creature58->flag7b4 = 0;
            CCModelObject* model = paperdoll110->creature58->GetModelObject();
            model->v51();
            CCObject* creature = paperdoll110->creature58;
            creature->appearance7b0->ResetHead();
            paperdoll110->ClearPlayerCharMorph();
            if (msg[1] == 1) {
                if (msg[2] == 0)
                    paperdoll110->LoadHeadPreset(0.0f, false, false);
                C2DASource* table = g_rules->gdaStore->FindTable(7);
                if (table != 0 && msg[2] == 0) {
                    int row = 1;
                    int rowCount = table->vf14();
                    std::wstring name;
                    for (int i = 0; i < rowCount; ++i) {
                        table->GetStringByRowIndex(i, 0xb49ca166, &name);
                        bool eq = ((ECBase::ECString*)&name)->EqualsNoCase((ECBase::ECString*)&std::wstring("default"));
                        if (eq) {
                            row = i;
                            break;
                        }
                    }
                    float f58 = 0, f64 = 0, f5c = 0, f54 = 0, f68 = 0;
                    int iv70 = 0;
                    float f6c = 0;
                    table->GetFloatByRowIndex(row, 0x5b84aec7, &f58);
                    table->GetFloatByRowIndex(row, 0x97a92b07, &f64);
                    table->GetFloatByRowIndex(row, 0xefbefd6c, &f5c);
                    table->GetFloatByRowIndex(row, 0xdb253899, &f54);
                    table->GetFloatByRowIndex(row, 0x3a4bfc34, &f68);
                    table->GetIntByRowIndex(row, 0xc9210008, &iv70);
                    table->GetFloatByRowIndex(row, 0x39950924, &f6c);
                    CCObject* obj = paperdoll110->attr5c.Get();
                    if (obj) {
                        AppearanceData** data = obj->attr598.GetAddress_0xC();
                        (*data)->a=f58; (*data)->b=f64; (*data)->c=f5c; (*data)->d=f68; (*data)->e=f54;
                        (*data)->f.Set((float)iv70); (*data)->g=f6c;
                    }
                }
            }
        }
        paperdoll110->UpdateCharGenScreenshot();
        ((CCCreature*)paperdoll110->attr5c.Get())->SetIsPlayerCharacter(1);
        ((CCCreature*)paperdoll110->attr5c.Get())->UpdatePortrait();
        std::vector<GUI::SliderEntry> entries(0);
        paperdoll110->BuildSliderEntries(&entries);
        AddAppearanceSlider(40, 0, &entries);
        AddAppearanceSlider(44, 1, &entries);
        AddAppearanceSlider(45, 1, &entries);
        AddAppearanceSlider(46, 1, &entries);
        AddAppearanceSlider(47, 1, &entries);
        AddAppearanceSlider(48, 1, &entries);
        AddAppearanceSlider(49, 1, &entries);
        AddAppearanceSlider(8, 1, &entries);
        AddAppearanceSlider(9, 1, &entries);
        AddAppearanceSlider(34, 1, &entries);
        AddAppearanceSlider(35, 1, &entries);
        AddAppearanceSlider(36, 1, &entries);
        AddAppearanceSlider(41, 2, &entries);
        AddAppearanceSlider(42, 2, &entries);
        AddAppearanceSlider(43, 2, &entries);
        AddAppearanceSlider(37, 2, &entries);
        AddAppearanceSlider(38, 2, &entries);
        AddAppearanceSlider(39, 2, &entries);
        AddAppearanceSlider(10, 3, &entries);
        AddAppearanceSlider(6, 3, &entries);
        AddAppearanceSlider(4, 3, &entries);
        AddAppearanceSlider(5, 3, &entries);
        AddAppearanceSlider(7, 3, &entries);
        AddAppearanceSlider(16, 3, &entries);
        AddAppearanceSlider(17, 3, &entries);
        AddAppearanceSlider(30, 4, &entries);
        AddAppearanceSlider(27, 4, &entries);
        AddAppearanceSlider(25, 4, &entries);
        AddAppearanceSlider(24, 4, &entries);
        AddAppearanceSlider(29, 4, &entries);
        AddAppearanceSlider(22, 4, &entries);
        AddAppearanceSlider(23, 4, &entries);
        AddAppearanceSlider(26, 4, &entries);
        AddAppearanceSlider(28, 4, &entries);
        AddAppearanceSlider(0, 5, &entries);
        AddAppearanceSlider(1, 5, &entries);
        AddAppearanceSlider(2, 5, &entries);
        AddAppearanceSlider(3, 5, &entries);
        AddAppearanceSlider(11, 6, &entries);
        AddAppearanceSlider(15, 6, &entries);
        AddAppearanceSlider(12, 6, &entries);
        AddAppearanceSlider(13, 6, &entries);
        AddAppearanceSlider(14, 6, &entries);
        AddAppearanceSlider(18, 6, &entries);
        AddAppearanceSlider(19, 6, &entries);
        AddAppearanceSlider(20, 6, &entries);
        AddAppearanceSlider(21, 6, &entries);
        AddAppearanceSlider(31, 7, &entries);
        AddAppearanceSlider(32, 7, &entries);
        AddAppearanceSlider(33, 7, &entries);
        AddAppearanceSlider(50, 8, &entries);
        AddAppearanceSlider(51, 8, &entries);
        AddAppearanceSlider(52, 8, &entries);
        AddAppearanceSlider(53, 8, &entries);
        AddAppearanceSlider(54, 8, &entries);
        AddAppearanceSlider(55, 8, &entries);
        AddAppearanceSlider(56, 8, &entries);
        AddAppearanceSlider(57, 8, &entries);
        if (!unk150 && unk114 >= 0) {
            std::wstring path(L"GUICharGen.AppearanceSliders.");
            path.FUN_004C3700(unk114);
            path.append(L".Value");
            unk150 = new SmartData::TokenStringNotifier(&path, new CharGenUpdateBeardMessage, this);
            unk150->Refresh();
        }
    }
    return true;
}
