#include "SelectScreenshotMessage.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace GUI {
class GUIScreenshotInfo;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* begin;
    T* end;
    T* capacityEnd;

    __forceinline unsigned int size() const {
        return begin == 0 ? 0 : static_cast<unsigned int>(end - begin);
    }
    __forceinline const T& operator[](unsigned int n) const {
        if (n >= size())
            _invalid_parameter_noinfo();
        return begin[n];
    }
    __forceinline const T& Get(unsigned int index) const {
        if (index < size()) {
            return (*this)[index];
        }
        return s_default;
    }
    const T* At(unsigned int index) const;
    static T s_default;
};
}

namespace SmartData {
template<class T> class NoMemberLookup;
template<class T> class IndexedPointerMemberLookup;
template<class T> class InternalStorage;
class ObserverNotification;
template<class T, template<class> class Lookup, template<class> class Storage, class Notification>
class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetValue(T value);
    T GetValue();
    __declspec(noinline) const T* GetAddress() const { return &value; }
    T* GetMutableAddress();
    int unk4, unk8;
    T value;
};
}
namespace GUI {
class GUIScreenshotInfo {
public:
    int pad0[0x1b8 / 4];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1b8;
};
class GUICommunityFeatures {
public:
    char pad0[0x128];
    SmartData::Attribute<ECBase::ECDynArray<GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr128;
    int pad144[(0x174 - 0x144) / 4];
    int field174;
    bool HandleMessage_SelectScreenshotMessage(void* message);
};
}

// FUNCTION: 0x00623240
bool GUI::GUICommunityFeatures::HandleMessage_SelectScreenshotMessage(void* message)
{
    const SelectScreenshotMessage* m = static_cast<const SelectScreenshotMessage*>(message);
    if (m->unk4 >= 0 &&
        m->unk4 < static_cast<int>(attr128.GetAddress()->size()) &&
        attr128.GetAddress()->Get(m->unk4) != 0 &&
        (*attr128.GetAddress()->At(m->unk4))->attr1b8.GetValue() != m->unk8) {
        (*attr128.GetMutableAddress()->At(m->unk4))->attr1b8.SetValue(reinterpret_cast<const bool&>(m->unk8));
        field174 += (m->unk8 == true) ? 1 : -1;
        return true;
    }
    return false;
}

