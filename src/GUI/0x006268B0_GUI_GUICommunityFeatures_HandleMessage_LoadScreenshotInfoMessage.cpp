#include "ECBase/ECString.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <map>
extern template class std::map<ECBase::ECString, ECBase::ECString>;
// VC8 moves locals containing character arrays into the GS buffer area.
// Use aligned scoped storage to retain the original local ordering while
// constructing and destroying an actual ECString through its public API.
class ScreenshotString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    ScreenshotString(const ScreenshotString&);
    ScreenshotString& operator=(const ScreenshotString&);
public:
    __forceinline ScreenshotString(const wchar_t* text) {
        // VC8 supports an explicit constructor call on existing storage.
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~ScreenshotString() {
        ((ECBase::ECString*)storage)->ECBase::ECString::~ECString();
    }
    __forceinline ECBase::ECString& get() {
        return *(ECBase::ECString*)storage;
    }
};
struct LocString {
    int id;
    int unk4;
    ScreenshotString text;
    int tail;
    LocString(unsigned int stringId);
    __forceinline ~LocString() {}


    ECBase::ECString& GetText() const;
};
struct String {
    float WideToFloat();
};
namespace ECFileAccess {
struct JPGFileAccess {
    int unk0;
    void* handle;
    int pad[16];
    bool ok;
    char pad2[3];
    std::map<ECBase::ECString, ECBase::ECString> map;
    int pad3[21];
    JPGFileAccess(void* path, void* b, void* c, void* d);
    ~JPGFileAccess();
};
}
namespace GUI { struct GUIScreenshotInfo; }
namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    int size() { return first == 0 ? 0 : last - first; }
    __forceinline T* at(unsigned i) {
        if (i < (unsigned)(first == 0 ? 0 : last - first)) {
            if (i >= (unsigned)(first == 0 ? 0 : last - first)) _invalid_parameter_noinfo();
            return first + i;
        }
        return &s_default;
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
struct Attribute {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual void Set(const T& value);
    void* GetAddress_0xC();
};
template<template<class> class Lookup, template<class> class Storage, class Notification>
struct Attribute<bool, Lookup, Storage, Notification> {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual void Set(bool value);
};
template<template<class> class Lookup, template<class> class Storage, class Notification>
struct Attribute<float, Lookup, Storage, Notification> {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual void Set(float value);
};
}
namespace GUI {
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrP;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrB;
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrF;
typedef ECBase::ECDynArray<GUIScreenshotInfo*> DynArr;
typedef SmartData::Attribute<DynArr, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrArr;
struct GUIScreenshotInfo {
    char pad0[0x58];
    AttrP path;      // 0x58
    char pad1[0x80 - 0x58 - sizeof(AttrP)];
    AttrP a80;
    char pad2[0xa8 - 0x80 - sizeof(AttrP)];
    AttrP aa8;
    char pad3[0xd0 - 0xa8 - sizeof(AttrP)];
    AttrP ad0;
    char pad4[0xf8 - 0xd0 - sizeof(AttrP)];
    AttrP af8;
    char pad5[0x120 - 0xf8 - sizeof(AttrP)];
    AttrP a120;
    char pad6[0x148 - 0x120 - sizeof(AttrP)];
    AttrP a148;
    char pad7[0x170 - 0x148 - sizeof(AttrP)];
    AttrP a170;
    char pad8[0x198 - 0x170 - sizeof(AttrP)];
    AttrF a198;
    char pad9[0x1a8 - 0x198 - sizeof(AttrF)];
    AttrB a1a8;
    char padA[0x1ec - 0x1a8 - sizeof(AttrB)];
    bool loaded;
};
class GUICommunityFeatures {
public:
    char pad0[0x128];
    AttrArr shots;
    bool HandleMessage_LoadScreenshotInfoMessage(void* message);
};
}
extern int DAT_00AF0448;
extern int DAT_00AF0458;


__forceinline void SetStatus(GUI::AttrB& attr, ECBase::ECString& value, const LocString& localized) { attr.Set(value == localized.GetText()); }

// FUNCTION: 0x006268B0
bool GUI::GUICommunityFeatures::HandleMessage_LoadScreenshotInfoMessage(void* message)
{
    int idx = ((int*)message)[1];
    DynArr* arr = (DynArr*)shots.GetAddress_0xC();
    if (idx >= 0) {
        if (idx < arr->size()) {
            GUIScreenshotInfo* info = *arr->at(idx);
            if (info != 0 && !info->loaded) {
                ECFileAccess::JPGFileAccess f(info->path.GetAddress_0xC(), (void*)DAT_00AF0448, (void*)DAT_00AF0458, (void*)2);
                if (f.handle != (void*)-1 && f.ok) {
                    {
                        ScreenshotString key(L"Hero");
                        ECBase::ECString& v = f.map[key.get()];
                        info->af8.Set(v);
                    }
                    {
                        ScreenshotString key(L"HeroClassID");
                        ECBase::ECString& v = f.map[key.get()];
                        info->a120.Set(v);
                    }
                    {
                        ScreenshotString key(L"Date");
                        ECBase::ECString& v = f.map[key.get()];
                        info->ad0.Set(v);
                    }
                    {
                        ScreenshotString key(L"Status");
                        SetStatus(info->a1a8, f.map[key.get()], LocString(0x5c000));
                    }
                    {
                        ScreenshotString key(L"Title");
                        ECBase::ECString& v = f.map[key.get()];
                        info->a80.Set(v);
                    }
                    {
                        ScreenshotString key(L"Description");
                        ECBase::ECString& v = f.map[key.get()];
                        info->aa8.Set(v);
                    }
                    {
                        ScreenshotString key(L"Type");
                        ECBase::ECString& v = f.map[key.get()];
                        info->a170.Set(v);
                    }
                    {
                        ScreenshotString key(L"Status");
                        ECBase::ECString& v = f.map[key.get()];
                        info->a148.Set(v);
                    }
                    {
                        ScreenshotString key(L"Aspect");
                        ECBase::ECString& v = f.map[key.get()];
                        info->a198.Set(((String*)&v)->WideToFloat());
                    }
                    info->loaded = true;
                } else {
                    ScreenshotString empty(L"");
                    info->path.Set(empty.get());
                }
            }
        }
    }
    return true;
}
