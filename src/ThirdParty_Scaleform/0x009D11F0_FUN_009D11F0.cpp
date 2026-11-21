namespace GMemory { void __stdcall Free(void*); }
class FUN_009D0C90 { public: void Dispose(); };
// Releases the embedded containers and their allocated buffers.
// FUNCTION: 0x009D11F0
void __fastcall FUN_009D11F0(char* p) {
 ((FUN_009D0C90*)(p+0x1f0))->Dispose();
 ((FUN_009D0C90*)(p+0x1dc))->Dispose();
 ((FUN_009D0C90*)(p+0x1c8))->Dispose();
 ((FUN_009D0C90*)(p+0x1b4))->Dispose();
 ((FUN_009D0C90*)(p+0x1a0))->Dispose();
 ((FUN_009D0C90*)(p+0x18c))->Dispose();
 ((FUN_009D0C90*)(p+0x178))->Dispose();
 ((FUN_009D0C90*)(p+0x164))->Dispose();
 ((FUN_009D0C90*)(p+0x150))->Dispose();
 if (*(void**)(p+0x14c)) GMemory::Free(*(void**)(p+0x14c));
 if (*(void**)(p+0x140)) GMemory::Free(*(void**)(p+0x140));
 ((FUN_009D0C90*)(p+0x11c))->Dispose();
 if (*(void**)(p+0x118)) GMemory::Free(*(void**)(p+0x118));
 if (*(void**)(p+0xec)) GMemory::Free(*(void**)(p+0xec));
 ((FUN_009D0C90*)(p+0xd0))->Dispose();
 if (*(void**)(p+0xcc)) GMemory::Free(*(void**)(p+0xcc));
 if (*(void**)(p+0xc0)) GMemory::Free(*(void**)(p+0xc0));
 if (*(void**)(p+0xb4)) GMemory::Free(*(void**)(p+0xb4));
 if (*(void**)(p+0xa8)) GMemory::Free(*(void**)(p+0xa8));
 ((FUN_009D0C90*)(p+0x8c))->Dispose();
 if (*(void**)(p+0x88)) GMemory::Free(*(void**)(p+0x88));
 ((FUN_009D0C90*)(p+0x6c))->Dispose();
 ((FUN_009D0C90*)(p+0x58))->Dispose();
 ((FUN_009D0C90*)(p+0x44))->Dispose();
 ((FUN_009D0C90*)(p+0x30))->Dispose();
 if (*(void**)(p+0x2c)) GMemory::Free(*(void**)(p+0x2c));
 if (*(void**)(p+0x20)) GMemory::Free(*(void**)(p+0x20));
 if (*(void**)(p+0x14)) GMemory::Free(*(void**)(p+0x14));
}
