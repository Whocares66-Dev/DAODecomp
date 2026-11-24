#pragma once
#include <xutility>
extern unsigned int DAT_00c348b4;
namespace ECBase { template<class T> class ECDynArray; }  // ECBase/ECDynArray.h (HostilityRow holds only a pointer)
namespace Gff4 {
class BlockRef {
public:
    void* a; int b, c;
    void SetUInt32(unsigned int fieldId, void* value);
    void* GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
    void ResizeList(unsigned int count);
    void SetListElementDword(int index, int* value);
    unsigned int GetRawDword(unsigned int id, unsigned int* out);
    unsigned int GetListCount();
    unsigned int GetListElementDword(int n);
};
class FieldType {
public:
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};
class Template { public: void AddField(unsigned int id, FieldType typeWord); };
}
class HostilityRow {
public:
    HostilityRow();
    int FindGroupIndex(unsigned int group);
    int IsHostileTo(unsigned int group);
    void Save(void* saveStruct);
    int RemoveHostileGroup(unsigned int group);
    void Clear();
    int AddHostileGroup(unsigned int group);
    void Load(void* saveStruct);
    static void DefineSaveStruct(void* schema);
    int unk0;
    ECBase::ECDynArray<unsigned int>* groups;
};
