#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "Messages/Private/ObserverArray.h"
#include "MapTrail.h"  // verified class header (tools/adopt.py)
#include "Gff4/BlockRef.h"
#include "MapLocationConnection.h"  // verified class header (tools/adopt.py)

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};

}

namespace SmartData {
template<class A, class B, class C, class D> class Attribute {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    ECBase::ECDynArray<unsigned int>* GetAddress_0xC();
    ~Attribute();
};
}

namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};

class BaseAt20 {
public:
    virtual ~BaseAt20();
    char pad[0x38 - 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public BaseAt20 {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

class MapNoteList : public SmartData::SmartObject {
public:
    virtual ~MapNoteList();
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, int, int, int> mapNotes;
};

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
    Vec4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};

class RenderQuery {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    // slot 0x48 / 4 = 18
    virtual void Project(const Vec4& pos, int& outA, int& outB, bool& outC);
};

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    // slot 0x24 / 4 = 9
    virtual void* GetDeviceObject();
};

extern GraphicsDevice* g_graphics;

namespace Stub {
class Object {
public:
    RenderQuery* GetDword_0xC0();
};
}

struct WorldObject {
    int pad0[72];   // up to +0x120
    float posX;     // +0x120
    float posY;     // +0x124
    float posZ;     // +0x128
};

namespace World {
int __cdecl ObjectScreenX(WorldObject* object);
}

extern "C" void __cdecl _invalid_parameter_noinfo();

template <class T> class VectorAtOrEmpty {
public:
    static char s_empty;
};

class MapObject {
public:
    template <class T> void* VectorAtOrEmpty(unsigned int index);
};

namespace Gff4 {
}

class Attr {
public:
    int pad0[4];
    float GetFloat_0xC();
};

class MapTravelPoint {
public:
    int pad0[0x58 / 4];   // +0x00 .. +0x54
    Attr x;               // +0x58
    Attr y;               // +0x68
    void WriteToSave(void* writer);
};

class MapLocation {
public:
    char pad0[0x1C0];
    MapLocationConnection* connFirst;
    MapLocationConnection* connLast;
    MapLocationConnection* connEnd;
    unsigned int GetConnectionCount();
};

// From src/World/0x007C4120_MapNoteList_MapNoteList.cpp
// FUNCTION: 0x007C4120
MapNoteList::~MapNoteList()
{
    mapNotes.GetAddress_0xC()->Clear(0);
    mapNotes.unk24();
}

// From src/World/0x007C4EB0_World_ObjectScreenX.cpp
// FUNCTION: 0x007C4EB0
int __cdecl World::ObjectScreenX(WorldObject* object)
{
    int result = 0;
    int outB = 0;
    bool outC = false;
    Stub::Object* dev = (Stub::Object*)g_graphics->GetDeviceObject();
    RenderQuery* query = dev->GetDword_0xC0();
    query->Project(Vec4(object->posX, object->posY, object->posZ, 1.0f), result, outB, outC);
    return result;
}

// From src/World/0x007C5510_MapObject_VectorAtOrEmpty.cpp
// FUNCTION: 0x007C5510
template <> void* MapObject::VectorAtOrEmpty<MapTrail>(unsigned int index)
{
    ECBase::ECDynArray<MapTrail>* self = (ECBase::ECDynArray<MapTrail>*)this;
    if (index < (unsigned int)self->size()) {
        if (!(index < (unsigned int)self->size())) _invalid_parameter_noinfo();
        return self->RawFirst() + index;
    }
    return &::VectorAtOrEmpty<MapTrail>::s_empty;
}

// From src/World/0x007C5790_MapTravelPoint_WriteToSave.cpp
// FUNCTION: 0x007C5790
void MapTravelPoint::WriteToSave(void* writer)
{
    Gff4::BlockRef* w = reinterpret_cast<Gff4::BlockRef*>(writer);
    if (*(int*)writer != 0) {
        float v = x.GetFloat_0xC();
        w->SetFloat(0x419a, &v);
        v = y.GetFloat_0xC();
        w->SetFloat(0x419b, &v);
    }
}

// From src/World/0x007C5A70_MapLocation_GetConnectionCount.cpp
// FUNCTION: 0x007C5A70
unsigned int MapLocation::GetConnectionCount()
{
    MapLocationConnection* first = connFirst;
    if (first == 0)
        return 0;
    return ((int)connLast - (int)first) >> 4;
}
