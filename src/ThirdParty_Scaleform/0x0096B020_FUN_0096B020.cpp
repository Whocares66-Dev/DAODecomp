#include <string.h>
template<class T> struct GPoint { T x, y; };
struct GMatrix2D { float m[6]; void TransformByInverse(GPoint<float>*, const GPoint<float>&) const; };
void __fastcall FUN_00911590(void**, void*, unsigned);
// Calculates per-entry hit results and propagates them through covered entries.
// FUNCTION: 0x0096B020
void __fastcall FUN_0096B020(char* self, void*, void** results, const GPoint<float>* point, int unused) {
    int count = *(int*)(self + 0xa8);
    int i = 0;
    while (i < count) {
        char* entry = *(char**)(*(char**)(self + 0xa4) + 4 + i * 8);
        
        if (*(unsigned short*)(entry + 0x68) > 0) {
            if (!results[1]) {
                typedef void (__thiscall *Resize)(void**, unsigned);
                ((Resize)FUN_00911590)(results, count);
                memset(results[0], 1, count);
            }
            GMatrix2D matrix; for (int k = 0; k < 6; ++k) matrix.m[k] = ((float*)(entry + 0x48))[k];
            GPoint<float> transformed;
            matrix.TransformByInverse(&transformed, *point);
            char* output = (char*)results[0] + i;
            typedef char (__thiscall *HitTest)(void*, GPoint<float>*, int);
            *output = (*(HitTest**)(entry))[12](entry, &transformed, 1);
            int j = i + 1;
            while (j < count) {
                char* next = *(char**)(*(char**)(self + 0xa4) + 4 + j * 8);
                if (next && *(int*)(next + 0x18) > *(unsigned short*)(entry + 0x68)) break;
                ((char*)results[0])[j] = ((char*)results[0])[i];
                ++j;
            }
            i = j - 1;
        }
        ++i;
    }
}
