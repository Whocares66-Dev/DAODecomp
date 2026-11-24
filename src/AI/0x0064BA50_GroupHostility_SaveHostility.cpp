// The verified BlockRef header omits these two nonvirtual operations.
#define GetStructFieldRef(outBlockRef, fieldId) GetStructFieldRef(outBlockRef, fieldId); void GetStructListField(void* out, unsigned int id); void* GetStructListElement(void* out, unsigned int index)
#include "HostilityRow.h"
#undef GetStructFieldRef
#include "ECBase/ECDynArray.h"

class GroupHostility {
public:
    void SaveHostility(void* saveStruct);
    ECBase::ECDynArray<HostilityRow*>* hostility;
};

// FUNCTION: 0x0064BA50
void GroupHostility::SaveHostility(void* saveStruct)
{
    ECBase::ECDynArray<HostilityRow*>* v;
    Gff4::BlockRef local;
    int elem[3];
    if (*(int*)saveStruct != 0) {
        ((Gff4::BlockRef*)saveStruct)->GetStructListField(&local, 0x4042);
        if (local.a != 0) {
            v = hostility;
            if (v == 0) {
                local.ResizeList(0);
                return;
            }
            unsigned int n = v->size();
            local.ResizeList(n);
            for (unsigned int index = 0; index < n; ++index) {
                HostilityRow* row = (*v)[index];
                local.GetStructListElement(elem, index);
                row->Save(elem);
            }
        }
    }
}
