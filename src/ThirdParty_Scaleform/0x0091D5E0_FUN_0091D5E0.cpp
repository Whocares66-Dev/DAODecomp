#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct Data { unsigned length, capacity; volatile long refs; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
struct GLock { int pad[12]; void Lock(); void Unlock(); };
class GFxMovieDataDef { public: class LoadTaskData { public:
    int pad0[0x74/4]; int unk74; int pad78[(0xe4-0x78)/4]; GLock lock; int unk114;
    void FUN_0091D190(Object*, int*);
    void FUN_0091D5E0(const char*, int);
}; };
// Constructs a string, passes it to the protected collection, and releases it.
// FUNCTION: 0x0091D5E0
void GFxMovieDataDef::LoadTaskData::FUN_0091D5E0(const char* s, int unused) {
    Object* obj = (Object*)&s;
    obj->FUN_0090F2A0(s);
    lock.Lock();
    ((LoadTaskData*)&unk114)->FUN_0091D190(obj, &unk74);
    lock.Unlock();
    Data* data = obj->data;
    if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0) GMemory::Free(data);
}
