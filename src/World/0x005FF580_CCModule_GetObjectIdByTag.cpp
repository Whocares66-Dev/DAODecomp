#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class CGameObjectArray { public: bool GetGameObject(unsigned id, CGameObject** out); };
class CClientExoApp { public: char pad0[0xcc]; CGameObjectArray* stubObject; };
extern CClientExoApp* g_clientExoApp;
extern bool DAT_00B59409;
namespace ECBase {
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
struct TagStringStorage {
    unsigned char bytes[sizeof(ECBase::ECString)];
    TagStringStorage(ECBase::ECString* tag);
    __forceinline ~TagStringStorage() { ((ECBase::ECString*)bytes)->~ECString(); }
};
inline void* operator new(size_t, TagStringStorage& storage) throw() { return storage.bytes; }
__forceinline TagStringStorage::TagStringStorage(ECBase::ECString* tag) {
    new (*this) ECBase::ECString(tag->Left(0x40));
}
// FUNCTION: 0x005FF580
int CCModule::GetObjectIdByTag(ECBase::ECString* tag, unsigned objectType, unsigned skip) {
    TagStringStorage storage(tag);
    ECBase::ECString& s = *(ECBase::ECString*)storage.bytes;
    CGameObjectArray* objects = 0;
    const wchar_t* p = s.c_str();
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


