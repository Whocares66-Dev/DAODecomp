#include <string.h>
struct Obj { char pad[0xaec]; unsigned* data; void Copy(unsigned* out); };
// Forwards eleven words from the object buffer or a zeroed fallback word.
// FUNCTION: 0x0094D900
void Obj::Copy(unsigned* out) {
    unsigned* src = data;
    unsigned local[11];
    if (src) {
        memcpy(out, src, 44);
    } else {
        *(unsigned short*)&local[10] = 0;
        memcpy(out, local, 44);
    }
}
