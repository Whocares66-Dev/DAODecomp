#include <string.h>
class GMemory { public: static void __stdcall Free(void*); };
struct Entry { int* ptr; int unk4; };
class ArrayData { public: Entry* data; unsigned unk4, unk8; void FUN_00924580(unsigned); };
// Removes entries whose associated object is no longer active.
// FUNCTION: 0x009BFDF0
void __fastcall FUN_009BFDF0(int* p)
{
    int i = p[15] - 1;
    if (i >= 0) {
        ArrayData* data = (ArrayData*)(p + 14);
        do {
            Entry* __restrict entry = &data->data[i];
            if (entry->unk4) {
                int* obj = entry->ptr;
                if (!*(char*)(obj + 1)) {
                    if (entry->ptr && --*entry->ptr == 0) GMemory::Free(entry->ptr);
                    entry->ptr = 0;
                    entry->unk4 = 0;
                }
            }
            if (!entry->unk4) {
                if (p[18] == 1) {
                    unsigned n = p[19];
                    p[18] = 0;
                    unsigned flags = n >> 30;
                    if (flags) {
                        if ((unsigned char)(flags >> 1) & 1) {
                            if (0 < (n & 0x3fffffff)) goto skipfree;
                        }
                        if (flags & 1) goto skipfree;
                    }
                    p[19] = n & 0xc0000000;
                    if (p[17]) GMemory::Free((void*)p[17]);
                    p[17] = 0;
                } else {
                    void* dest = (void*)(p[17] + i * 4);
                    memmove(dest, (char*)dest + 4, (p[18] - i) * 4 - 4);
                    --p[18];
                }
            skipfree:
                if (data->unk4 == 1) data->FUN_00924580(0);
                else {
                    Entry* __restrict removed = &data->data[i];
                    int* obj = removed->ptr;
                    if (obj && --*obj == 0) GMemory::Free(obj);
                    memmove(data->data + i, data->data + i + 1, (data->unk4 - i) * 8 - 8);
                    --data->unk4;
                }
            }
        } while (--i >= 0);
    }
}



