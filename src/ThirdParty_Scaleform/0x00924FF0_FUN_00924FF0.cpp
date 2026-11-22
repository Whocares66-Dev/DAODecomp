#include "Elem16.h"  // verified class header (tools/adopt.py)
struct Tail {
    Elem16* data;
    unsigned count;
    int unk8;
    void FUN_00924320(int n);
    void FUN_00924FF0(const Tail& other);
};
// Copies the source's 16-byte elements into this buffer after preparing its storage.
// FUNCTION: 0x00924FF0
void Tail::FUN_00924FF0(const Tail& other) {
    FUN_00924320(other.count);
    for (unsigned i = 0; i < count; ++i) {
        *reinterpret_cast<Elem16*>(reinterpret_cast<char*>(data) + i * 16) =
            *reinterpret_cast<const Elem16*>(reinterpret_cast<const char*>(other.data) + i * 16);
    }
}
