#include "SmartData/IAttribute.h"
#include "SmartData/MemberIterator.h"
struct GFxValue {
    GFxValue() : type(0) {}
    int type, unk4;
    union { double number; const wchar_t* string; bool boolean; } value;
    __forceinline void SetString(const wchar_t* s) { type=5; value.string=s; }
    __forceinline void SetBoolean(bool b) { type=2; value.boolean=b; }
    __forceinline void SetNumber(double n) { type=3; value.number=n; }
};
namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L=NoMemberLookup, class S=InternalStorage, class N=ObserverNotification> class Attribute {
public:
    int unk0, unk4, unk8, unkC;
    Attribute(const T& value);
    ~Attribute();
    bool SetFromAttribute(void* other);
    int* GetTypeTag();
    T Get();
};
}
template<> SmartData::Attribute<float>::Attribute(const float& value) throw();
class GuiMovie {
public:
    void Invoke(const char* method, GFxValue* result, GFxValue* args, int count);
};
namespace ECBase { class ECString; }
class DebugOptions {
public:
    int pad[7];
    float* GetSliderRange(void* name);
};
class CClientOptions {
public:
    int pad[0x57c/4];
    DebugOptions debugOptions;
};
extern CClientOptions* g_ClientOptions;
namespace GUI {
class ScaleformManager {
public:
    GuiMovie* FindMovie(const ECBase::ECString& name);
};
class GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIScene();
    virtual void OnShow();
    int pad[0x70/4];
    SmartData::Attribute<std::wstring> filename;
};
class GUIDebugOptions : public GUIScene {
public:
    virtual void OnShow();
};
}
extern GUI::ScaleformManager* g_scaleformManager;
// FUNCTION: 0x0072A5C0
void GUI::GUIDebugOptions::OnShow()
{
    GUIScene::OnShow();
    GuiMovie* movie = g_scaleformManager->FindMovie(*(ECBase::ECString*)((Stub*)&filename)->GetAddress_0xC());
    if (movie) {
        SmartData::Attribute<bool> attrB(false);
        union { int integer; float real; int* tag; } temporary;
        temporary.integer = 0;
        SmartData::Attribute<int> attrI(temporary.integer);
        temporary.real = 0.0f;
        SmartData::Attribute<float> attrF(temporary.real);
        DebugOptions* dbo = &g_ClientOptions->debugOptions;
        SmartData::MemberIterator it(dbo ? (char*)dbo + 0x1c : 0);
        if (it.IsValid()) {
            temporary.tag = ((SmartData::IAttribute*)&attrB)->IAttribute::GetTypeTag();
            do {
                if (((SmartData::IAttribute*)it.GetValue())->GetTypeTag() == temporary.tag) {
                    attrB.SetFromAttribute(it.GetValue());
                    GFxValue args[2];
                    args[0].SetString(((std::wstring*)it.GetName())->c_str());
                    args[1].SetBoolean(attrB.Get());
                    movie->Invoke("DebugOptions.AddToggle", 0, args, 2);
                } else if (((SmartData::IAttribute*)it.GetValue())->GetTypeTag() == ((SmartData::IAttribute*)&attrI)->IAttribute::GetTypeTag()) {
                    attrI.SetFromAttribute(it.GetValue());
                    GFxValue args[4];
                    args[0].SetString(((std::wstring*)it.GetName())->c_str());
                    args[1].SetNumber(attrI.Get());
                    args[2].SetNumber(dbo->GetSliderRange(it.GetName())[0]);
                    args[3].SetNumber(dbo->GetSliderRange(it.GetName())[1]);
                    movie->Invoke("DebugOptions.AddSlider", 0, args, 4);
                } else if (((SmartData::IAttribute*)it.GetValue())->GetTypeTag() == attrF.GetTypeTag()) {
                    attrF.SetFromAttribute(it.GetValue());
                    GFxValue args[4];
                    args[0].SetString(((std::wstring*)it.GetName())->c_str());
                    args[1].SetNumber(attrF.Get());
                    args[2].SetNumber(dbo->GetSliderRange(it.GetName())[0]);
                    args[3].SetNumber(dbo->GetSliderRange(it.GetName())[1]);
                    movie->Invoke("DebugOptions.AddSlider", 0, args, 4);
                }
                it.MoveNext();
            } while (it.IsValid());
        }
    }
}
