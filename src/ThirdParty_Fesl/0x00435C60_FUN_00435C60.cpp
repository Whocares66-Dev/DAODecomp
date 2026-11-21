#include <string.h>
struct FeslRecord { int data[32]; int name[4]; };
struct FeslCollection {
    virtual unsigned count();
    virtual FeslRecord* at(unsigned);
    int **items;
    void FUN_00435C60(const char* name, unsigned destination);
};
namespace Fesl { struct Allocator { static Allocator* GetInstance(); virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* allocate(unsigned, int); virtual void release(void*, int); }; }
void __fastcall FUN_00434ED0(int **, void*, int*, int*);
__forceinline void CopyRecords(int* first, int* last, int* dest) {
    memmove(dest, first, (char*)last - (char*)first);
}
// Finds a named record and moves it to a new allocation.
// FUNCTION: 0x00435C60
void FeslCollection::FUN_00435C60(const char* name, unsigned destination) {
    FeslRecord record;
    unsigned index = 0;
    for (unsigned i = 0; i < count(); ++index, ++i) {
        FeslRecord* p = at(i);
        if (strcmp((const char*)p->name, name) == 0) { record = *p; break; }
    }
    if (index < count()) {
        int **v = items;
        if (v && (int)index < v[1] - v[0] && (int)index >= 0) {
            int* pos = ((int* volatile*)v)[0] + index;
            int value = *pos;
            int* last = ((int* volatile*)v)[1];
            if (pos + 1 < last) CopyRecords(pos + 1, last, pos);
            --v[1];
            Fesl::Allocator::GetInstance()->release((void*)value, 0);
        }
        if (items) {
            FeslRecord* p = (FeslRecord*)Fesl::Allocator::GetInstance()->allocate(0x90, 0);
            int value = (int)p;
            if (p) memset(p, 0, 0x90);
            *p = record;
            int **v = items;
            int *pos = v[0] + destination;
            if (v[1] == v[2] || pos != v[1]) FUN_00434ED0(v, pos, pos, &value);
            else { int* last = v[1]++; if (last) *last = (int)p; }
        }
    }
}




