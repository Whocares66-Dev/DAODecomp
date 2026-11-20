#include <string.h>
struct FUN_009802B0Receiver { char pad[12]; int refs; void FUN_009802B0(); };
__forceinline void release(FUN_009802B0Receiver* p) { --p->refs; if (p->refs == 0) p->FUN_009802B0(); }
struct FUN_009804B0Receiver { FUN_009802B0Receiver* FUN_009804B0(const char*); };

template<class T> __forceinline FUN_009802B0Receiver* lookup(T* c, const char* name) { return c->strings.FUN_009804B0(name); }
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
struct FUN_00964F80Receiver {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(FUN_009802B0Receiver**);
 char pad[0x138]; struct { char pad[0x23c]; FUN_009804B0Receiver strings; } *context; char pad140[0x68]; int level;
 void FUN_00964F80(int);
};
// Formats a level name, interns it, and passes it to the virtual handler.
// FUNCTION: 0x00964F80
void FUN_00964F80Receiver::FUN_00964F80(int levelNumber) {
 level = levelNumber;
 char name[64] = {0};
 FUN_0090B0D0(name, 64, "_level%d", levelNumber);
 FUN_009802B0Receiver* value = lookup(context, name);
 ++value->refs;
 v9(&value);
 release(value);
}



