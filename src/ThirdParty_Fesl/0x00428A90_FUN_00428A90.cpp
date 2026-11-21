#include <intrin.h>
struct TelemApi;
namespace DirtySDK { TelemApi* TelemApiCreate(int, int); }
struct FeslRegistry;
struct FeslObject { void FUN_004362B0(int); FeslObject* FUN_00428A90(FeslRegistry*); };
struct FeslManager {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual FeslObject* f14();
};
struct FeslConfig {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual int f28();
};
extern FeslManager* DAT_00C1DA08;
extern FeslObject* DAT_00C1DA20;
extern int DAT_00AE199C, DAT_00AE1A8C, DAT_00AE1C14, DAT_00AE1C48, DAT_00AE1C50;
struct FeslRegistry { int pad[2]; void* entries[16]; };
// Initializes telemetry and registers its interfaces.
// FUNCTION: 0x00428A90
FeslObject* FeslObject::FUN_00428A90(FeslRegistry* registry) {
 FeslObject* self = this;
 void* volatile* p = (void* volatile*)self;
 p[1] = (void*)&DAT_00AE1A8C;
 p[2] = (void*)&DAT_00AE199C;
 p[0] = (void*)&DAT_00AE1C50;
 p[1] = (void*)&DAT_00AE1C48;
 ((void**)p)[2] = (void*)&DAT_00AE1C14;
 ((volatile int*)p)[4] = 1; ((int*)p)[5] = 0; ((int*)p)[6] = 0;
 FeslConfig* config = (FeslConfig*)DAT_00C1DA08->f14();
 int size = config->f28();
 p[3] = DirtySDK::TelemApiCreate(size, 1);
 for (int i = 0; i < 16; ++i) {
   if (!registry->entries[i]) { registry->entries[i] = (void*)(p+1); break; }
 }
 DAT_00C1DA20->FUN_004362B0((int)(p+2));
 return self;
}


