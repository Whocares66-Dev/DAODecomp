#include <stddef.h>
#include <intrin.h>
void* FUN_0041E210(size_t);
extern int DAT_00AE1A8C, DAT_00AE54AC, DAT_00AE54A4, DAT_00AE52EC;
struct Fesl_Buffer { char data[0x34]; Fesl_Buffer* Reset(); };
struct FeslObject {
 void* unk0; char pad04[0x28]; void* volatile unk2C; void* unk30; Fesl_Buffer buf;
 int unk68, unk6C, unk70, unk74, unk78; void* unk7C; int unk80; char unk84; char pad85[0x7f]; char unk104; char pad105[0x1f]; int unk124; char unk128, unk129, unk12A, pad12B; int unk12C, unk130; char unk134; char pad135[0x7f]; char unk1B4;
 FeslObject(); FeslObject* FUN_00435190(int, int); FeslObject* FUN_00435070();
};
// Initializes the object and its buffer and allocates its associated state.
// FUNCTION: 0x00435190
FeslObject* FeslObject::FUN_00435190(int a, int b) {
 this->FeslObject::FeslObject();
 unk2C = &DAT_00AE1A8C; unk0 = &DAT_00AE54AC; unk2C = &DAT_00AE54A4; _ReadWriteBarrier(); unk30 = &DAT_00AE52EC;
 buf.Reset();
 int x = *(volatile int*)&a; int y = *(volatile int*)&b;
 unk68 = 0; unk6C = 0; _ReadWriteBarrier(); unk70 = 0; unk74 = 0; unk78 = 0; unk80 = x; unk124 = 0; unk128 = 0; unk129 = 0; unk12A = 0; unk12C = y; unk130 = 0; unk1B4 = 0; unk84 = 0;
 void* p = FUN_0041E210(0x930); unk7C = p ? ((FeslObject*)p)->FUN_00435070() : 0;
 unk134 = 0; unk104 = 0; return this;
}



