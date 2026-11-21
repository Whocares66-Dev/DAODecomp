extern "C" void __cdecl _invalid_parameter_noinfo();
// Toggles selection on every screenshot, refreshes the selection list, and flips the next selection state.
class SelectNoneAllScreenshotsMessage;

namespace SmartData {
class NoMemberLookup;
class IndexedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class Lookup, class Storage, class Notification> class Attribute;

template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50();
    virtual void SetValue(bool value);
    int unk4[3];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline bool IsValidIndex(unsigned i) const {
        return first != 0 && i < (unsigned)(last - first);
    }
    __forceinline unsigned size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T& checkedElement(unsigned i) {
        if (i >= size())
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T* At(unsigned i) {
        if (i < size()) return &checkedElement(i);
        return &s_default;
    }
};
}

namespace SmartData {
template<class T> class Attribute<ECBase::ECDynArray<T>, IndexedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20();
    virtual void Refresh();
    ECBase::ECDynArray<T>* GetAddress_0xC();
    int unk4[6];
};
}

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttr;
typedef ECBase::ECDynArray<BoolAttr> BoolArray;
typedef SmartData::Attribute<BoolArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolListAttr;

namespace GUI {
class GUIScreenshots {
public:
    bool HandleMessage_SelectNoneAllScreenshotsMessage(const SelectNoneAllScreenshotsMessage& m);
    int pad0[0xF8 / 4];
    BoolListAttr listC;
    BoolListAttr listD;
    BoolListAttr listE;
    bool flag14C;
};
}

// FUNCTION: 0x007213B0
bool GUI::GUIScreenshots::HandleMessage_SelectNoneAllScreenshotsMessage(const SelectNoneAllScreenshotsMessage& m)
{
    unsigned i = 0;
    BoolArray* a = listC.GetAddress_0xC();
    for (; i < a->size(); ++i) {
        listC.GetAddress_0xC()->At(i)->SetValue(flag14C);
    }
    listC.Refresh();
    flag14C = (flag14C == 0);
    return true;
}
