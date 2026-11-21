namespace Fesl {
class Allocator {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void Free(void*, int);
    static Allocator* GetInstance();
};
}
void __stdcall FUN_0041CEC0(void*, int);
// The original passes the vector allocator in ECX; this shared free routine
// ignores that receiver and consumes only the two stack arguments.
typedef void (__thiscall *DeallocateCall)(int*, void*, int);
struct FeslArray { void** first; void** last; void** end; int allocator; };
// Frees each element, its backing array, and the array object.
// FUNCTION: 0x00433800
void __fastcall FUN_00433800(FeslArray** array) {
    if (*array) {
        for (void** p = (*array)->first, **end = (*array)->last; p != end; ++p)
            Fesl::Allocator::GetInstance()->Free(*p, 0);
        void** first = (*array)->first;
        if (first)
            reinterpret_cast<DeallocateCall>(FUN_0041CEC0)(
                &(*array)->allocator, first, ((*array)->end - (*array)->first) * 4);
        Fesl::Allocator::GetInstance()->Free(*array, 0);
        *array = 0;
    }
}



