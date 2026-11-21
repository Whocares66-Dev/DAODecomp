#include <vector>
extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" void _ReadWriteBarrier();
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadWriteBarrier, _ReadBarrier)
#include "SmartData/IAttribute.h"
// Updates the Enabled attributes of the beard appearance groups from the beard slider value.

namespace Messages {
    class CharGenUpdateBeardMessage;
}

namespace SmartData {
    class NoMemberLookup {};
    class CustomStorage {};
    class InternalStorage {};
    class ObserverNotification {};
    template<class T, class L, class S, class N>
    class Attribute {
    public:
        T Get();
    };
}

namespace SmartData {
template<> class Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void Set(bool value);
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T* At(unsigned i) { if (i < this->size()) return &std::vector<T>::operator[](i); return &s_default; }
    __forceinline T* AtGroup(unsigned i) { return At(i); }
};
}

namespace GUI {

template<class T>
class AppearanceSlider {
public:
    char pad0[0x9c];
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification> value;
};

class AppearanceSliderGroup {
public:
    char pad0[0x8c];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sub;
};

class GUICharGen {
public:
    char pad0[0x114];
    int unk114;
    Stub stub118;
    int pad11C[6];
    Stub stub134;
    bool HandleMessage_CharGenUpdateBeardMessage(const Messages::CharGenUpdateBeardMessage& msg);
};

}

__forceinline void CharGenBeardCall(GUI::AppearanceSliderGroup** g, int arg)
{
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* sub = &(*g)->sub;
    sub->Set(arg);
    sub->NotifyObservers();
}

// FUNCTION: 0x00737050
bool GUI::GUICharGen::HandleMessage_CharGenUpdateBeardMessage(const Messages::CharGenUpdateBeardMessage& msg)
{
    int idx = unk114;
    if (idx >= 0) {
        ECBase::ECDynArray<AppearanceSlider<float>*>* h = (ECBase::ECDynArray<AppearanceSlider<float>*>*)stub134.GetAddress_0xC();
        AppearanceSlider<float>** p = (AppearanceSlider<float>**)h->At(idx);
        float v = (*p)->value.Get();
        if (v > 1e-6f) {
            ECBase::ECDynArray<AppearanceSliderGroup*>* h2 = (ECBase::ECDynArray<AppearanceSliderGroup*>*)stub118.GetAddress_0xC();
            GUI::AppearanceSliderGroup** g;
            g = h2->AtGroup(5);
            SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* sub = &(*g)->sub;
            sub->Set(0);
            sub->NotifyObservers();
            g = h2->AtGroup(6);
            CharGenBeardCall(g, 0);
            return true;
        }
    }
    ECBase::ECDynArray<AppearanceSliderGroup*>* h3 = (ECBase::ECDynArray<AppearanceSliderGroup*>*)stub118.GetAddress_0xC();
    GUI::AppearanceSliderGroup** g3;
    g3 = h3->AtGroup(5);
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* sub = &(*g3)->sub;
    sub->Set(1);
    sub->NotifyObservers();
    g3 = h3->AtGroup(6);
    CharGenBeardCall(g3, 1);
    return true;
}

