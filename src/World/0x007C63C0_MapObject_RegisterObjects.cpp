// Candidate for 0x007C63C0 MapObject::RegisterObjects.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
extern "C" void __cdecl _invalid_parameter_noinfo();
class GameObject;
class CGameObjectArray;
class CCModule;
class MapLocation;

namespace ECBase {

template<class T> struct ECDynArray;
}
namespace SmartData {
template<class T> class NoMemberLookup;
template<class T> class IndexedPointerMemberLookup;
template<class T> class InternalStorage;
class ObserverNotification;
template<class T, template<class> class Lookup = NoMemberLookup,
         template<class> class Storage = InternalStorage, class Notification = ObserverNotification>
class Attribute {
public:
    int pad0[3];
    T value;
    T* Get();
};
template<>
class Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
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
    virtual void vf54(unsigned int id);
    unsigned int Get();
};
}


namespace ECBase {
template <class T>
struct ECDynArray {
    int hdr;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned int count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T* GetOrDefault(unsigned int i) {
        if (first != 0) {
            if (i < count()) return &ElementAt(i);
        }
        return &s_default;
    }
};
}

class CCModule {
public:
    int SetNamedSlot(ECBase::ECString* a, int b);
};

class CGameObjectArray {
public:
    unsigned int AddObject(unsigned int id, GameObject* obj);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* gameObjects;
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

class MapLocation {
public:
    void RegisterObject(int ownerMapId);
};

class MapObject {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int> field_0x4;
    char pad1[0xA8 - 8];
    SmartData::Attribute<ECBase::ECString> tag;
    SmartData::Attribute<ECBase::ECDynArray<MapLocation*>, SmartData::IndexedPointerMemberLookup> locations;
    void RegisterObjects();
};

// FUNCTION: 0x007C63C0
void MapObject::RegisterObjects()
{
    CGameObjectArray* arr = g_clientExoApp->gameObjects;
    typedef SmartData::Attribute<unsigned int> IdAttribute;
    typedef void (__thiscall *SetId)(IdAttribute*, unsigned int);
    SetId* slot = *reinterpret_cast<SetId**>(&field_0x4) + 21;
    unsigned int id = arr->AddObject(field_0x4.Get(), (GameObject*)this);
    (*slot)(&field_0x4, id);
    g_clientExoApp->GetModule()->SetNamedSlot(tag.Get(), (int)field_0x4.Get());
    std::vector<unsigned int>* vec = (std::vector<unsigned int>*)locations.Get();
    unsigned int i = 0;
    if (vec->size() > 0) {
        do {
            MapLocation** p = ((ECBase::ECDynArray<MapLocation*>*)vec)->GetOrDefault(i);
            (*p)->RegisterObject((int)field_0x4.Get());
            ++i;
        } while (i < vec->size());
    }
}
