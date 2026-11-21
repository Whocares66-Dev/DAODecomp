namespace GUI { class GUIScreenshotInfo; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* capacityEnd;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }
    __forceinline const T& operator[](unsigned i) const {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline const T& At(unsigned i) const {
        if (i < this->size())
            return (*this)[i];
        return s_default;
    }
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
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void Notify(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void SetValue(T value);
    const T* GetAddress() const;
    int unk4, unk8;
    T value;
};
}
namespace GUI {
class GUIScreenshotInfo {
public:
    int pad0[0x1b8/4];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1b8;
};
class GUICommunityFeatures {
public:
    int pad0[0x128/4];
    SmartData::Attribute<ECBase::ECDynArray<GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr128;
    int pad144[(0x174-0x144)/4];
    int field174;
    bool HandleMessage_UnselectAllScreenshotsMessage(void* message);
};
}
// FUNCTION: 0x00623310
bool GUI::GUICommunityFeatures::HandleMessage_UnselectAllScreenshotsMessage(void* message)
{
    GUICommunityFeatures* volatile self = this;
    unsigned i=0;
    const ECBase::ECDynArray<GUIScreenshotInfo*>* a = attr128.GetAddress();
    for(; i < a->size(); ++i) {
        GUIScreenshotInfo* info = attr128.GetAddress()->At(i);
        info->attr1b8.SetValue(false);
    }
    attr128.Notify();
    self->field174 = 0;
    return true;
}



