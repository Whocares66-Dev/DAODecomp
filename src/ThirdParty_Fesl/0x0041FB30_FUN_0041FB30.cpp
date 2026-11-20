#include <intrin.h>
namespace Fesl {
class Allocator {
public:
    static Allocator* GetInstance();
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c();
    virtual void Free(void*, int);
};
}
// Removes the last linked node and updates the tail and count.
// FUNCTION: 0x0041FB30
void __fastcall FUN_0041FB30(int* self) {
    int* node = (int*)self[12];
    if (node && node != (int*)self[13]) {
        _ReadWriteBarrier();
        while (node) {
            _ReadWriteBarrier();
            int* next = (int*)node[2];
            if (next == (int*)self[13]) {
                if (*(char*)&self[15]) {
                    Fesl::Allocator* allocator = Fesl::Allocator::GetInstance();
                    allocator->Free(next, 3);
                }
                self[13] = (int)node;
                node[2] = 0;
                self[3] = self[13] + 12;
                --self[14];
                return;
            }
            node = next;
        }
    }
}



