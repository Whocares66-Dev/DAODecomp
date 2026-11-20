#include <string.h>
namespace FESL { void* Alloc(unsigned int, int, int); }
namespace DirtySDK {
int DirtyMemGroupQuery();
struct ProtoAriesRef {
    int unk0, unk4;
    char pad8[0x58];
    int unk60;
    char pad64[4];
    int unk68;
    char pad6c[8];
    int unk74;
    char* unk78;
    char pad7c[8];
    char* unk84;
    char pad88[0xe];
    short unk96;
    char pad98[0x260];
    char unk2f8[4];
};
// FUNCTION: 0x00446090
ProtoAriesRef* ProtoAriesCreate(int size) {
    int group = DirtyMemGroupQuery();
    ProtoAriesRef* ref = (ProtoAriesRef*)FESL::Alloc(size * 2 + 0x2fc, 0x70617269, group);
    if (!ref) return 0;
    memset(ref, 0, 0x2fc);
    ref->unk68 = size;
    ref->unk84 = ref->unk2f8;
    ref->unk74 = size;
    ref->unk4 = group;
    ref->unk78 = ref->unk2f8 + size;
    ref->unk0 = 0;
    ref->unk60 = 0;
    ref->unk96 = 0;
    return ref;
}
}


