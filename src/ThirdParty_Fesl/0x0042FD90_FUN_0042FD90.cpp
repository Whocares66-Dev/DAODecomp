#include <string.h>

void* __stdcall FUN_0042A320(int count);
void __fastcall FUN_004215A0(void* owner, void*, void* storage, int capacity);

struct FeslArray {
    int* first;
    int* last;
    int* end;

    void FUN_0042FD90(int* position, const int* value);
};

// Both allocator calls receive the array in ECX and the remaining arguments on the stack.
typedef void* (__thiscall *Allocate)(FeslArray*, int);
typedef void (__thiscall *Release)(FeslArray*, void*, int);

// Inserts one element, adjusting an aliased source before shifting the tail.
// FUNCTION: 0x0042FD90
void FeslArray::FUN_0042FD90(int* position, const int* value) {
    if (last != end) {
        const int* source = value;
        if (value >= position && value < last)
            source = value + 1;
        if (last)
            *last = last[-1];

        int* previous = last - 1;
        int count = previous - position;
        memmove(last - count, position, (char*)previous - (char*)position);
        *position = *source;
        ++last;
    } else {
        int capacity = last - first;
        if (capacity)
            capacity *= 2;
        else
            capacity = 1;

        int* storage = (int*)reinterpret_cast<Allocate>(FUN_0042A320)(this, capacity);
        int bytes = (char*)position - (char*)first;
        int* dest = (int*)memmove(storage, first, bytes) + (bytes >> 2);
        if (dest)
            *dest = *value;
        bytes = (char*)last - (char*)position;
        dest = (int*)memmove(dest + 1, position, bytes) + (bytes >> 2);

        reinterpret_cast<Release>(FUN_004215A0)(this, first, end - first);
        last = dest;
        first = storage;
        end = storage + capacity;
    }
}
