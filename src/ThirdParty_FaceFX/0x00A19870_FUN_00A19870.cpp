#include <intrin.h>
namespace OC3Ent { namespace Face {
struct FxMasterBoneList {
    virtual ~FxMasterBoneList();
    void* data;
    int count;
    int capacity;
};
void FxFree(void*, int);
}}
void FUN_00A19440(void*, void*);

// Destroys the bone list elements and frees their storage.
// FUNCTION: 0x00A19870
OC3Ent::Face::FxMasterBoneList::~FxMasterBoneList() {
    _ReadWriteBarrier();
    void* start = data;
    void* end = (char*)start + capacity * 0x58;
    FUN_00A19440(start, end);
    OC3Ent::Face::FxFree(data, count * 0x58);
    data = 0;
    capacity = 0;
    count = 0;
}



