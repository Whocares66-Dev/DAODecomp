extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)
#include <windows.h>
// Metadata and LocString use the project's out-of-line wstring declarations.
#define wstring ECStringWString
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#undef wstring
#include <LocString.h>


extern int DAT_00AF0448;
extern int DAT_00AF0458;

namespace ECBase {
template<class T> class ECDynArray {
public:
    struct Bounds {
        T* first;
        T* last;
        __forceinline Bounds(const Bounds& other) : first(other.first) { if (first) last = other.last; }
    };
    int unk0;
    Bounds storage;
    T* capacityEnd;
    static T s_default;
    __forceinline unsigned size() const {
        Bounds b = storage;
        return b.first ? static_cast<unsigned>(b.last - b.first) : 0;
    }
    __forceinline const T& operator[](unsigned i) const {
        if (i < size()) {
            T* begin = storage.first;
            _ReadBarrier();
            return begin[i];
        }
        return s_default;
    }
};
}

namespace std {
template<class K, class V> class map {
public:
    V& operator[](const K& key);
    int pad[3];
};
}

class String {
public:
    float WideToFloat();
};

namespace SmartData {
template<class T> class NoMemberLookup;
template<class T> class IndexedPointerMemberLookup;
template<class T> class InternalStorage;
class ObserverNotification;
template<class T> struct AttributeParameter { typedef const T& Type; };
template<> struct AttributeParameter<float> { typedef float Type; };
template<> struct AttributeParameter<bool> { typedef bool Type; };

template<class T, template<class> class Lookup, template<class> class Storage, class Notification>
class Attribute : public IAttribute {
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
    virtual void SetValue(typename AttributeParameter<T>::Type value);
    __declspec(noinline) const T* GetAddress() const { return &value; }
    int unk4, unk8;
    T value;
};
}
namespace GUI {
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrStr;
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrFloat;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;
class GUIScreenshotInfo {
public:
    int pad0[0x58/4];
    AttrStr a58, a80, aA8, aD0, aF8, a120, a148, a170;
    AttrFloat a198;
    AttrBool a1A8;
    int pad1B8[(0x1d8-0x1b8)/4];
    AttrBool a1D8;
    int unk1E8;
    bool loaded;
};
}

namespace ECFileAccess {
class JPGFileAccess {
public:
    JPGFileAccess(std::wstring* path, int access, int share, int disposition);
    ~JPGFileAccess();
    void WriteExifIfAny(void* map);
    int pad0;
    void* handle;
    char pad8[0x48 - 8];
    bool ok;
    char pad49[3];
    std::map<std::wstring, std::wstring> exif;
    char pad58[0xac - 0x58];
};
}

namespace GUI {
class GUICommunityFeatures {
public:
    int pad0[0x128 / 4];
    SmartData::Attribute<ECBase::ECDynArray<GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr128;
    AttrFloat attr144;
    int pad154[(0x178 - 0x154) / 4];
    std::wstring field178;
    void ReadPendingScreenshot();
};
}

__forceinline void AssignLocalized(std::map<std::wstring, std::wstring>& exif, LocString& loc, const std::wstring& key) {
    std::wstring& dst = exif[key];
    dst = *loc.GetText();
}
__forceinline bool EqualsLocalized(std::map<std::wstring, std::wstring>& exif, LocString& loc, const std::wstring& key) {
    ECBase::ECString& cur = (ECBase::ECString&)exif[key];
    return cur.operator==(*(ECBase::ECString*)loc.GetText());
}
// FUNCTION: 0x00626D00
void GUI::GUICommunityFeatures::ReadPendingScreenshot()
{
    GUIScreenshotInfo* element;
    GUIScreenshotInfo* found = 0;
    unsigned int i = 0;
    const ECBase::ECDynArray<GUIScreenshotInfo*>* list = (const ECBase::ECDynArray<GUIScreenshotInfo*>*)attr128.GetAddress();
    for (; i < (unsigned int)list->size(); ++i) {
        element = (*list)[i];
        if (element != 0) {
            if (((ECBase::ECString*)element->a58.GetAddress())->EqualsNoCase((ECBase::ECString*)&field178)) {
                found = element;
                break;
            }
        }
    }
    ECFileAccess::JPGFileAccess file(&field178, DAT_00AF0448, DAT_00AF0458, 2);
    if (file.handle != (void*)-1 && file.ok) {
        { std::wstring key(L"Status"); AssignLocalized(file.exif, LocString(0x5c000), key); }
        bool isType;
        { std::wstring key("Type"); isType = EqualsLocalized(file.exif, LocString(0x61bbc), key); }
        if (isType) {
            std::wstring key("Type"); AssignLocalized(file.exif, LocString(0x615f3), key);
        }
        if (found != 0) {
            {
                std::wstring key(L"Hero");
                std::wstring& text = file.exif[key];
                found->aF8.SetValue((const ECBase::ECString&)text);
            }
            {
                std::wstring key(L"HeroClassID");
                std::wstring& text = file.exif[key];
                found->a120.SetValue((const ECBase::ECString&)text);
            }
            {
                std::wstring key(L"Date");
                std::wstring& text = file.exif[key];
                found->aD0.SetValue((const ECBase::ECString&)text);
            }
            {
                std::wstring key(L"Title");
                std::wstring& text = file.exif[key];
                found->a80.SetValue((const ECBase::ECString&)text);
            }
            {
                std::wstring key(L"Description");
                std::wstring& text = file.exif[key];
                found->aA8.SetValue((const ECBase::ECString&)text);
            }
            {
                std::wstring key(L"Type");
                std::wstring& text = file.exif[key];
                found->a170.SetValue((const ECBase::ECString&)text);
            }
            {
                found->a148.SetValue(*(ECBase::ECString*)LocString(0x5c000).GetText());
            }
            {
                std::wstring key(L"Aspect");
                std::wstring& text = file.exif[key];
                found->a198.SetValue(((String*)&text)->WideToFloat());
            }
            found->a1A8.SetValue(1);
            found->loaded = 1;
            found->a1D8.SetValue(1);
            attr128.NotifyObservers();
        } else {
            file.WriteExifIfAny(&file.exif);
        }
    }
    attr144.SetValue(0.0f);
    ((ECBase::ECString*)&field178)->Assign(L"");
}
