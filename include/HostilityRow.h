#pragma once
void __cdecl _invalid_parameter_noinfo();
extern unsigned int DAT_00c348b4;
namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    void InsertAt(const T* value, unsigned int index);
    void push_back(const T* value);
    void RemoveAt(unsigned int index);
    int pad0; T* first; T* last; int unkC;
    int Size() const { return first == 0 ? 0 : (int)(last - first); }
    bool IsEmpty() const { return first == 0 || Size() == 0; }
    T& operator[](unsigned int i) {
        if (i < (unsigned int)Size()) {
            if (!(i < (unsigned int)Size())) _invalid_parameter_noinfo();
            return first[i];
        }
        return DAT_00c348b4;
    }
};
}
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
