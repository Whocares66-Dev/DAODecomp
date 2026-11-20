#include <string.h>
#include <stddef.h>
namespace DirtySDK {
int __cdecl ProtoAriesPeek(void* self, void* a2, int a3, int a4);
struct ProtoAries {
    char pad7c[0x7c];
    int unk7c;
    int unk80;
    unsigned char* buffer;
};
// FUNCTION: 0x004468E0
int __cdecl ProtoAriesRecv(ProtoAries* self, void* a2, int a3, void* out, int size) {
    int result = ProtoAriesPeek(self, a2, a3, 0);
    if (result >= 0) {
        if (size > result) size = result;
        if (out) memcpy(out, self->buffer + 0xc, size);
        self->unk7c = 0;
        self->unk80 = 0;
    }
    return result;
}
}
