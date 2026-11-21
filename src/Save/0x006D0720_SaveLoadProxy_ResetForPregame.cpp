extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
};
}

namespace ECBase {
typedef std::wstring ECString;

template<class T> class ECDynArray {
public:
    struct Bounds {
        T* first;
        T* last;
    };

    int unk0;
    Bounds storage;
    static T s_default;

    __forceinline unsigned GetCount(const Bounds& range) const {
        return range.first == 0 ? 0 : static_cast<unsigned>(range.last - range.first);
    }

    __forceinline unsigned GetCount(T* begin) const {
        return begin == 0 ? 0 : static_cast<unsigned>(storage.last - begin);
    }

    __forceinline T& ElementAt(unsigned index, T* begin) {
        if (!(index < GetCount(begin)))
            _invalid_parameter_noinfo();
        return storage.first[index];
    }

    __forceinline T& At(unsigned index, T* begin) {
        if (begin && index < GetCount(begin))
            return ElementAt(index, begin);
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class NoMemberLookup {};
template<class T> class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual ~IAttribute();
    virtual int HasMember(unsigned);
    virtual void AddMember(unsigned, void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*, unsigned);
    virtual unsigned GetMemberId(void*);
    virtual void GetMemberName();
    virtual void vf20();
    virtual void NotifyObservers();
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
};

template<class T, template<class> class Lookup, class Storage, class Notification>
class Attribute : public IAttribute {
public:
    virtual void Set(const T&);

    struct Metadata {
        int unk4;
        int unk8;
    } metadata;
    T value;

    T* Get();
    __forceinline T* Value() { return this ? &value : 0; }
    __forceinline const Metadata* GetMetadata() { return this ? &metadata : 0; }
};
}

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification> StringAttribute;

class HeroInfo {
public:
    int pad0[0x70 / 4];
    StringAttribute unk70;
    ECBase::ECString unk98;
};

class SaveLoadProxy {
public:
    int pad0[0xbc / 4];
    StringAttribute strBC;
    StringAttribute strE4;
    int pad10C[(0x150 - 0x10c) / 4];
    SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> list150;

    void RefreshHeroes(bool);
    void ResetForPregame();
};

// FUNCTION: 0x006D0720
void SaveLoadProxy::ResetForPregame()
{
    StringAttribute* selected;
    RefreshHeroes(false);
    {
        ECBase::ECString empty(L"");
        selected = &strBC;
        selected->Set(empty);
    }
    {
        ECBase::ECString empty(L"");
        strE4.Set(empty);
    }

    ECBase::ECDynArray<HeroInfo*>* heroes = list150.Get();
    if (heroes->GetCount(heroes->storage)) {
        StringAttribute* source = &heroes->At(0, heroes->storage.first)->unk70;
        selected->value = *source->Value();
        selected->metadata.unk8 = source->GetMetadata()->unk8;
        strE4.Set(heroes->At(0, heroes->storage.first)->unk98);
    }
}
