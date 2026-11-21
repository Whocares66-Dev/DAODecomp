#include <string.h>
class GMemory { public: static void __stdcall Free(void*); };
struct ArrayData { void* data; int size; void FUN_00924580(unsigned); };
struct Entry { int* ptr; int value; };
// Removes inactive entries and their corresponding values.
// FUNCTION: 0x00937A90
void __fastcall FUN_00937A90(char* object) {
    int i = *(int*)(object + 0x34) - 1;
    if (i < 0) return;
    ArrayData* array = (ArrayData*)(object + 0x30);
    for (; i >= 0; --i) {
        Entry* entry = (Entry*)array->data + i;
        if (entry->value && !((char*)entry->ptr)[4]) {
            int* ptr = entry->ptr;
            if (ptr && --*ptr == 0) GMemory::Free(ptr);
            entry->ptr = 0; entry->value = 0;
        }
        if (!entry->value) {
            void**& values = *(void***)(object + 0x3c);
            int& count = *(int*)(object + 0x40);
            unsigned& capacity = *(unsigned*)(object + 0x44);
            if (count == 1) {
                unsigned packed = capacity;
                unsigned flags = packed >> 30;
                count = 0;
                if (flags) {
                    if ((unsigned char)(flags >> 1) & 1) {
                        if (0 < (packed & 0x3fffffff)) goto values_done;
                    }
                    if (flags & 1) goto values_done;
                }
                {
                    (volatile unsigned&)capacity = packed & 0xc0000000;
                    if (values) GMemory::Free(values);
                    *(void***)(object + 0x3c) = 0;
                }
            } else {
                memmove(values+i, values+i+1, (count-i-1)*4);
                --count;
            }
values_done:
            if (array->size == 1) array->FUN_00924580(0);
            else {
                Entry* __restrict removed = (Entry*)array->data + i;
                int* ptr = removed->ptr;
                if (ptr && --*ptr == 0) GMemory::Free(ptr);
                memmove((Entry*)array->data+i, (Entry*)array->data+i+1, (array->size-i-1)*8);
                --array->size;
            }
        }
    }
}
