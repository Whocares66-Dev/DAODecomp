#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Gff4/BlockRef.h"

namespace ECBase { template<class T> class ECDynArray; }

// Keep the independent legacy dependency declarations in their own namespaces.
namespace ECBase {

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
class BaseAt1C {
public:
    virtual ~BaseAt1C();
};

class BaseAt20 {
public:
    virtual ~BaseAt20();
    char pad[0x38 - 4];
};

class SmartObject : public Messages::MessageObserver, public BaseAt1C, public BaseAt20 {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

class MapNoteList : public SmartData::SmartObject {
public:
    MapNoteList();
    virtual ~MapNoteList();
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, int, int, int> mapNotes;
    char padTail[0x74 - 0x5c];
    static MapNoteList* s_instance;
    static void* GetMapNotes();
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {

template <class T>
class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    static T s_default;

    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }

    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }

    __forceinline T* GetOrDefault(unsigned int index) {
        if (first != 0) {
            if (index < size()) {
                return &ElementAt(index);
            }
        }
        return &s_default;
    }
};
template <class T> T ECDynArray<T>::s_default;

}

class MapLocation;

class LocationsAttr {
public:
    void* GetAddress_0xC();
};

class MapLocation {
public:
    char pad0[0x158];
};

class MapObject {
public:
    char pad0[0xD0];
    LocationsAttr locations;
    void* FindPinByString(void* areaTag);
};

namespace Gff4 {
}

class Attr {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void SetValue(float v);
};

class MapTravelPoint {
public:
    int pad0[0x58 / 4];   // +0x00 .. +0x54
    Attr x;               // +0x58
    int pad1[(0x68 - 0x58 - 4) / 4];
    Attr y;               // +0x68
    void LoadFromSave(Gff4::BlockRef* reader);
};

// From src/World/0x007C4300_MapNoteList_GetMapNotes.cpp
// FUNCTION: 0x007C4300
void* MapNoteList::GetMapNotes()
{
    if (s_instance == 0) {
        s_instance = new MapNoteList();
    }
    return (char*)s_instance + 0x58;
}

// From src/World/0x007C5E30_MapObject_FindPinByString.cpp
// FUNCTION: 0x007C5E30
void* MapObject::FindPinByString(void* areaTag)
{
    ECBase::ECDynArray<MapLocation*>* arr = (ECBase::ECDynArray<MapLocation*>*)locations.GetAddress_0xC();
    unsigned int count = arr->size();
    for (unsigned int i = 0; i < count; ++i) {
        MapLocation** slot = arr->GetOrDefault(i);
        void* other = ((LocationsAttr*)((char*)*slot + 0x158))->GetAddress_0xC();
        if (((ECBase::ECString*)areaTag)->operator==(*(const ECBase::ECString*)other)) {
            return *arr->GetOrDefault(i);
        }
    }
    return 0;
}

// From src/World/0x007C66E0_MapTravelPoint_LoadFromSave.cpp
// FUNCTION: 0x007C66E0
void MapTravelPoint::LoadFromSave(Gff4::BlockRef* reader)
{
    if (*(int*)reader != 0) {
        int zero = 0;
        x.SetValue(reader->GetFloat(0x419a, *((float*)&zero)));
        zero = 0;
        y.SetValue(reader->GetFloat(0x419b, *((float*)&zero)));
    }
}
