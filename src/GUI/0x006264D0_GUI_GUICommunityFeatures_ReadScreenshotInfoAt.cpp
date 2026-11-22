#include <windows.h>
#define wstring ECStringWString
#include "ECBase/ECString.h"
#undef wstring
extern "C" void __cdecl _invalid_parameter_noinfo();

// Keep the metadata ABI string distinct from ECString's standard string.
#include "ECFileAccess/ImageTextInfo.h"

namespace std {
template<class K, class V>
struct map<K*, V> : map<K, V> {
    V& operator[](const K& key);
};
}

class Stub {
public:
    void* GetAddress_0xC();
    char GetByte_0xC();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline const T& operator[](unsigned i) const {
        if (i >= size()) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline const T& Get(unsigned i) const {
        if (i < size()) return (*this)[i];
        return s_default;
    }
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
    const T* GetAddress() const;
    unsigned char GetValue() const;
    int unk4, unk8;
    T value;
};
}

namespace ECFileAccess {
class JPGFileAccess {
public:
    JPGFileAccess(const ECBase::ECString* path, void* b, void* c, void* d);
    virtual ~JPGFileAccess();
    void WriteExifIfAny(ImageTextInfo* arg);
    HANDLE handle;
    char pad0[0x48 - 8];
    unsigned char isDragonAgeImage;
    char pad1[0x4c - 0x49];
    ImageTextInfo imageText;
    std::wstring name;
};
}

namespace GUI {
class GUIScreenshotInfo;

class GUIScreenshotInfo {
public:
    int pad0[0x58/4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a80;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> aa8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ad0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> af8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a120;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a148;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a170;
    int pad198[(0x1d8-0x198)/4];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1d8;
};

class GUICommunityFeatures {
public:
    int pad0[0x128/4];
    SmartData::Attribute<ECBase::ECDynArray<GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr128;
    void ReadScreenshotInfoAt(int index);
};
}

extern int DAT_00af0448;
extern int DAT_00af0458;

// FUNCTION: 0x006264D0
void GUI::GUICommunityFeatures::ReadScreenshotInfoAt(int index)
{
    if (index < 0) {
        return;
    }
    const ECBase::ECDynArray<GUIScreenshotInfo*>* arr = attr128.GetAddress();
    if (index >= (int)arr->size()) return;
    GUIScreenshotInfo* info = arr->Get(index);
    if (info == 0) {
        return;
    }
    if (info->a1d8.GetValue() != 1) {
        return;
    }
    ECFileAccess::JPGFileAccess jpg(info->a58.GetAddress(), (void*)DAT_00af0448, (void*)DAT_00af0458, (void*)2);
    if (jpg.handle != (HANDLE)-1 && jpg.isDragonAgeImage == 1) {
        ECFileAccess::ImageTextInfo imageText((std::wstring()));
        {
            std::wstring key(L"Hero");
            std::wstring& v = reinterpret_cast<std::map<std::wstring*, std::wstring>&>(imageText.entries)[key];
            v = *reinterpret_cast<const std::wstring*>(info->af8.GetAddress());
        }
        {
            std::wstring key(L"HeroClassID");
            std::wstring& v = reinterpret_cast<std::map<std::wstring*, std::wstring>&>(imageText.entries)[key];
            v = *reinterpret_cast<const std::wstring*>(info->a120.GetAddress());
        }
        {
            std::wstring key(L"Date");
            std::wstring& v = reinterpret_cast<std::map<std::wstring*, std::wstring>&>(imageText.entries)[key];
            v = *reinterpret_cast<const std::wstring*>(info->ad0.GetAddress());
        }
        {
            std::wstring key(L"Description");
            std::wstring& v = reinterpret_cast<std::map<std::wstring*, std::wstring>&>(imageText.entries)[key];
            v = *reinterpret_cast<const std::wstring*>(info->aa8.GetAddress());
        }
        {
            std::wstring key(L"Title");
            std::wstring& v = reinterpret_cast<std::map<std::wstring*, std::wstring>&>(imageText.entries)[key];
            v = *reinterpret_cast<const std::wstring*>(info->a80.GetAddress());
        }
        {
            std::wstring key(L"Type");
            std::wstring& v = reinterpret_cast<std::map<std::wstring*, std::wstring>&>(imageText.entries)[key];
            v = *reinterpret_cast<const std::wstring*>(info->a170.GetAddress());
        }
        {
            std::wstring key(L"Status");
            std::wstring& v = reinterpret_cast<std::map<std::wstring*, std::wstring>&>(imageText.entries)[key];
            v = *reinterpret_cast<const std::wstring*>(info->a148.GetAddress());
        }
        jpg.WriteExifIfAny(&imageText);
        info->a1d8.SetValue(false);
    }
}
