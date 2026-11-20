#include <intrin.h>
struct FxBuf { void* ptr; int capacity; int unk10; };
struct FxData { int unk00; int count; FxBuf buf; };
struct FxTicker { FxTicker* FUN_00A0E350(int arg); };
namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
void FUN_00A118E0(FxTicker* a, void* b);
// FUNCTION: 0x00A1A880
FxTicker* FUN_00A1A880(FxTicker* self, FxData* data) {
    int count = data->count;
    FUN_00A118E0(self->FUN_00A0E350((int)data)->FUN_00A0E350((int)&count), &data->buf);
    data->count = count;
    if (count == 0) {
        FxBuf* b = &data->buf;
        void* oldData = b->ptr;
        b->ptr = 0;
        _ReadWriteBarrier();
        int cap = b->capacity;
        b->capacity = 0;
        b->unk10 = 0;
        OC3Ent::Face::FxFree(oldData, cap * 4);
    }
    return self;
}
