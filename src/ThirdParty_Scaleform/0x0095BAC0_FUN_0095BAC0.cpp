#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


struct RefHolder {
    int unk0;
    GRefCountBaseImpl* unk4;
    void* FUN_0095BAC0(GRefCountBaseImpl* value);
};
// FUNCTION: 0x0095BAC0
void* RefHolder::FUN_0095BAC0(GRefCountBaseImpl* value) {
    if (value) value->AddRef();
    if (unk0 == 0 && unk4 != 0) ((GFxResource*)unk4)->Release();
    unk4 = value;
    unk0 = 0;
    return this;
}
