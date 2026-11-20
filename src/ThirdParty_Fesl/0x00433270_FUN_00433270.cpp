#include <string.h>
struct FeslAllocator { void* FUN_0041CE80(unsigned, int); };
struct FeslBuffer {
    char* begin; char* current; char* end;
    void FUN_00433270(const char*, const char*);
};
extern char DAT_00C1DA14;
extern char DAT_00C1DA15;
// FUNCTION: 0x00433270
void FeslBuffer::FUN_00433270(const char* first, const char* last) {
    unsigned count = (unsigned)(last - first) + 1;
    if (count > 1) {
        begin = (char*)((FeslAllocator*)((char*)this + 12))->FUN_0041CE80(count, 0);
        current = begin;
        end = begin + count;
    } else {
        begin = &DAT_00C1DA14; current = &DAT_00C1DA14; end = &DAT_00C1DA15;
    }
    char* dst = begin;
    memmove(dst, first, (unsigned)(last - first));
    current = dst + (last - first);
    *current = 0;
}


