extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
class wstring {
public:
    int unk0;
    union { wchar_t* ptr; wchar_t buf[8]; } storage;
    unsigned size;
    unsigned capacity;
    ~wstring();
};
}
class CGameObject { public: char pad0[0x14]; unsigned char objectType; };
class CGameObjectArray { public: bool GetGameObject(unsigned id, CGameObject** out); };
class CClientExoApp { public: char pad0[0xcc]; CGameObjectArray* stubObject; };
extern CClientExoApp* g_clientExoApp;
extern bool DAT_00B59409;
namespace ECBase {
class ECString {
public:
    std::wstring text;
    ECString Left(unsigned n);
    bool EqualsNoCase(const wchar_t* str);
};
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    T* At(unsigned i);
    __forceinline unsigned Count() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline bool IsValid(unsigned i) const { return first != 0 && i < Count(); }
    __forceinline T& Get(unsigned i) { if (i < Count()) { _ReadWriteBarrier(); return first[i]; } return s_default; }
};
}
class CCModule {
public:
    struct TagIndexEntry { wchar_t name[0x42]; int objectId; };
    char pad0[0x198];
    ECBase::ECDynArray<TagIndexEntry> tagIndex;
    unsigned FindTagIndex(const wchar_t* tag);
    int GetObjectIdByTag(ECBase::ECString* tag, unsigned objectType, unsigned skip);
};
// FUNCTION: 0x005FF580
int CCModule::GetObjectIdByTag(ECBase::ECString* tag, unsigned objectType, unsigned skip) {
    ECBase::ECString s = tag->Left(0x40);
    CGameObjectArray* objects = 0;
    const wchar_t* p = s.text.storage.ptr;
    if(s.text.capacity < 8) p = s.text.storage.buf;
    unsigned index = FindTagIndex(p);
    volatile unsigned skipLeft = skip;
    for (; tagIndex.IsValid(index); ++index) {
        if (!s.EqualsNoCase(tagIndex.Get(index).name)) break;
        if (!objects) objects = g_clientExoApp->stubObject;
        CGameObject* obj;
        if (objects->GetGameObject(tagIndex.Get(index).objectId, &obj) == DAT_00B59409 && objectType == obj->objectType) {
            if (!(unsigned&)skipLeft) return tagIndex.At(index)->objectId;
            --(unsigned&)skipLeft;
        }
    }
    return -1;
}


