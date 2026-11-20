namespace DirtySDK {
struct TelemApiRef {
    void* proto;
    int memGroup;
    char pad8[0x88];
    int unk90;
    char pad94[0x420];
    int unk4B4;
};
void TelemApiUpdate(TelemApiRef*);
int ProtoAriesClose(void*);
void ProtoAriesDestroy(void*);
}
namespace FESL {
void Free(void*, int, int);
}

namespace DirtySDK {
// FUNCTION: 0x00445CC0
void TelemApiDestroy(TelemApiRef* ref) {
    if (ref->proto != 0) {
        ref->unk4B4 = 0;
        TelemApiUpdate(ref);
        ref->unk90 = 0;
        if (ref->proto != 0) {
            ProtoAriesClose(ref->proto);
            ProtoAriesDestroy(ref->proto);
            ref->proto = 0;
        }
    }
    FESL::Free(ref, 0x74656c6d, ref->memGroup);
}
}
