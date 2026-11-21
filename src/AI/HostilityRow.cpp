#include "../../include/HostilityRow.h"

void operator delete(void* p);

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    void _Tidy();
    int size() { return first == 0 ? 0 : ((int)last - (int)first) >> 2; }
    bool empty() { return first == 0 || size() == 0; }
    T& front() {
        if (first == 0 || size() == 0) return DAT_00c348b4;
        if (!(0u < (unsigned int)size())) _invalid_parameter_noinfo();
        return first[0];
    }
};
}


// From src/AI/0x0064B570_HostilityRow_HostilityRow.cpp
// FUNCTION: 0x0064B570
HostilityRow::HostilityRow() {
    unk0 = -1;
    groups = 0;
}

// From src/AI/0x0064B5B0_HostilityRow_FindGroupIndex.cpp
// FUNCTION: 0x0064B5B0
int HostilityRow::FindGroupIndex(unsigned int group) {
    if (groups == 0 || groups->IsEmpty()) {
        return -1;
    }
    int lo = -1;
    int hi = groups->Size() - 1;
    while (hi - lo > 1) {
        int mid = (hi + lo) / 2;
        if (group <= (*groups)[mid]) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    if ((*groups)[hi] == group) {
        return hi;
    }
    return -1;
}

// From src/AI/0x0064B690_HostilityRow_Save.cpp
// FUNCTION: 0x0064B690
void HostilityRow::Save(void* saveStruct) {
    Gff4::BlockRef* block = (Gff4::BlockRef*)saveStruct;
    if (block->a) {
        Gff4::BlockRef local;
        saveStruct = (void*)unk0;
        block->SetUInt32(0x4043, &saveStruct);
        block->GetStructFieldRef(&local, 0x4044);
        if (local.a) {
            unsigned int count = groups ? groups->Size() : 0;
            local.ResizeList(count);
            for (unsigned int i = 0; i < count; ++i) {
                saveStruct = (void*)(*groups)[i];
                local.SetListElementDword(i, (int*)&saveStruct);
            }
        }
    }
}

// From src/AI/0x0064B810_HostilityRow_IsHostileTo.cpp
// FUNCTION: 0x0064B810
int HostilityRow::IsHostileTo(unsigned int group) {
    return FindGroupIndex(group) != -1;
}

// From src/AI/0x0064BB10_HostilityRow_RemoveHostileGroup.cpp
// FUNCTION: 0x0064BB10
int HostilityRow::RemoveHostileGroup(unsigned int group) {
    if (groups != 0) {
        int index = FindGroupIndex(group);
        if (index != -1) {
            groups->RemoveAt(index);
            return true;
        }
    }
    return false;
}

// From src/AI/0x0064BB80_HostilityRow_Clear.cpp
// FUNCTION: 0x0064BB80
void HostilityRow::Clear()
{
    if (groups != 0) {
        while (!((std::vector<unsigned int>*)groups)->empty()) {
            RemoveHostileGroup(((std::vector<unsigned int>*)groups)->front());
        }
        std::vector<unsigned int>* v = (std::vector<unsigned int>*)groups;
        if (v != 0) {
            v->_Tidy();
            operator delete(v);
        }
        groups = 0;
    }
}

// From src/AI/0x0064BC00_HostilityRow_AddHostileGroup.cpp
// FUNCTION: 0x0064BC00
int HostilityRow::AddHostileGroup(unsigned int group) {
 unsigned int index = 0;
 if (!groups) groups = new ECBase::ECDynArray<unsigned int>(0);
 if (!groups->Size()) { groups->push_back(&group); return 1; }
 {
  unsigned int value = group;
  while (index < (unsigned int)groups->Size()) {
   if (value == (*groups)[index]) return 0;
   if (value < (*groups)[index]) {
    groups->InsertAt(&group,index); return 1;
   }
   ++index;
  }
 }
 groups->push_back(&group); return 1;
}

// From src/AI/0x0064BD20_HostilityRow_Load.cpp
// FUNCTION: 0x0064BD20
void HostilityRow::Load(void* saveStruct) {
    Gff4::BlockRef* r = (Gff4::BlockRef*)saveStruct;
    if (*(int*)saveStruct != 0) {
        unsigned int tmp = (unsigned int)unk0;
        unk0 = (int)r->GetRawDword(0x4043, &tmp);
        int sub[3];
        r->GetStructFieldRef(sub, 0x4044);
        if (sub[0] != 0) {
            Gff4::BlockRef* list = (Gff4::BlockRef*)sub;
            unsigned int count = list->GetListCount();
            unsigned int n = 0;
            if (count > 0) {
                do {
                    unsigned int group = list->GetListElementDword(n);
                    AddHostileGroup(group);
                    n = n + 1;
                } while (n < count);
            }
        }
    }
}

// From src/AI/0x0064BDA0_HostilityRow_DefineSaveStruct.cpp
// FUNCTION: 0x0064BDA0
void HostilityRow::DefineSaveStruct(void* schema)
{
    ((Gff4::Template*)schema)->AddField(0x4043, Gff4::FieldType(4));
    ((Gff4::Template*)schema)->AddField(0x4044, Gff4::FieldType(0x80000004));
}

