namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    ~wstring();
};
}

namespace Gff4 {
class Block;
class BlockRef {
public:
    Block* block;
    unsigned int unk4;
    unsigned int offset;
    std::wstring* GetStringById(std::wstring* out, unsigned int id, void* defaultValue);
    unsigned int GetRawDword(unsigned int id, unsigned int* out);
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    unsigned int GetListCount();
    BlockRef* GetStructListElement(BlockRef* out, unsigned int index);
};
}

template<class Storage>
class SavedMapName {
    Storage data[sizeof(std::wstring) / sizeof(Storage)];
public:
    __forceinline std::wstring* Get() { return reinterpret_cast<std::wstring*>(data); }
    __forceinline SavedMapName(Gff4::BlockRef& save, unsigned int id, unsigned int* fallback) {
        save.GetStringById(Get(), id, fallback);
    }
    __forceinline ~SavedMapName() { Get()->~wstring(); }
};

class MapObject {
public:
    void LoadFromSave(Gff4::BlockRef* save);
};

namespace SmartData {
template <class T>
class Attribute {
public:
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
    virtual void Set(T value);
    int pad[3];
};
}

class WorldMap {
public:
    char pad0[0x68];
    SmartData::Attribute<MapObject*> primaryMap;
    SmartData::Attribute<MapObject*> secondaryMap;
    char pad1[0x10];
    SmartData::Attribute<unsigned int> guiStatus;
    char pad2[0x10];
    SmartData::Attribute<unsigned int> lastClickedPinIndex;
    MapObject* FindMapByName(std::wstring* name);
    void ReadFromSave(Gff4::BlockRef* saveStruct);
};

// FUNCTION: 0x00701250
void WorldMap::ReadFromSave(Gff4::BlockRef* saveStruct)
{
    unsigned int vals[3];
    unsigned int index = 0;
    struct { Gff4::BlockRef elem, list, tmpBuf; } refs;
    if (saveStruct->block != 0) {
        Gff4::BlockRef& list = refs.list;
        saveStruct->GetStructListField(&list, 0x418f);
        if (list.block != 0) {
            Gff4::BlockRef& elem = refs.elem;
            elem.block = 0;
            elem.unk4 = 0;
            elem.offset = 0;
            vals[0] = list.GetListCount();
            index = 0;
            if (vals[0] > 0) do {
                Gff4::BlockRef* e = list.GetStructListElement(&refs.tmpBuf, index);
                elem.block = e->block;
                elem.unk4 = e->unk4;
                elem.offset = e->offset;
                if (!elem.block) {
                    ++index;
                    continue;
                } else {
                    vals[2] = 0;
                    SavedMapName<unsigned int> name(elem, 0x4190, &vals[2]);
                    MapObject* m = FindMapByName(name.Get());
                    if (m != 0) {
                        m->LoadFromSave(&elem);
                    }
                }
                index++;
            } while (index < vals[0]);
        }
        vals[0] = 0;
        SavedMapName<wchar_t> primaryName(*saveStruct, 0x418d, &vals[0]);
        primaryMap.Set(FindMapByName(primaryName.Get()));

        vals[2] = 0;
        SavedMapName<wchar_t> secondaryName(*saveStruct, 0x418e, &vals[2]);
        secondaryMap.Set(FindMapByName(secondaryName.Get()));

        vals[1] = 0;
        guiStatus.Set(saveStruct->GetRawDword(0x4196, &vals[1]));

        vals[1] = 0;
        lastClickedPinIndex.Set(saveStruct->GetRawDword(0x4197, &vals[1]));
    }
}
