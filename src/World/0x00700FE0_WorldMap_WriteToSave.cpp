#include <vector>
struct MapObject;

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int pad[2];
    void SetStringById(unsigned int id, void* value);
    void SetUInt32(unsigned int id, void* value);
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    void* GetStructListElement(void* out, unsigned int index);
    void ResizeList(int n);
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

extern wchar_t g_emptyString[];

struct MapObject {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void SaveToStruct(void* out);
    char pad0[0xa8 - 4];
    Stub tag;
};

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N> class Attribute {
public:
    int pad0[4];
    T Get();
};
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    int pad0[0x54 / 4];
};
}

class WorldMap : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~WorldMap();
    ECBase::ECDynArray<MapObject*> maps;
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> primaryMap;
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> secondaryMap;
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fadeMap;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> guiStatus;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> guiTravelStatus;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> lastClickedPinIndex;
    void WriteToSave(Gff4::BlockRef* saveStruct);
};

// FUNCTION: 0x00700FE0
void WorldMap::WriteToSave(Gff4::BlockRef* saveStruct)
{
    Gff4::BlockRef* save = saveStruct;
    if (saveStruct->a != 0) {
        MapObject* secondary;
        MapObject* primary = primaryMap.Get();
        secondary = secondaryMap.Get();
        if (primary) save->SetStringById(0x418d, primary->tag.GetAddress_0xC()); else save->SetStringById(0x418d, g_emptyString);
        if (secondary) save->SetStringById(0x418e, secondary->tag.GetAddress_0xC()); else save->SetStringById(0x418e, g_emptyString);

        Gff4::BlockRef list;
        Gff4::BlockRef elem;
        save->GetStructListField(&list, 0x418f);
        if (list.a != 0) {
            unsigned count = maps.size();
            list.ResizeList(count);
            unsigned int index = 0;
            if (index < count) {
                do {
                    list.GetStructListElement(&elem, index);
                    maps[index]->SaveToStruct(&elem);
                    index = index + 1;
                } while (index < count);
            }
        }
        unsigned int value = guiStatus.Get();
        save->SetUInt32(0x4196, &value);
        value = lastClickedPinIndex.Get();
        save->SetUInt32(0x4197, &value);
    }
}
