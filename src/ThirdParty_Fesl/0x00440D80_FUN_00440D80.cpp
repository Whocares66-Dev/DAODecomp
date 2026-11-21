#include <string.h>
namespace Physics { struct MemoryReadStream { MemoryReadStream* vfunction8(const char*); }; }
void __stdcall FUN_0041CEC0(void*, int);
struct FeslBuffer { char *begin, *current, *end; Physics::MemoryReadStream alloc; void FUN_00433270(const char*, const char*); };
namespace Fesl { struct FeslDateTime { int pad0[15]; int unk3C[15]; FeslDateTime* FUN_0043C3A0(const FeslDateTime&); }; }
struct FeslRecord { FeslBuffer buffer; Fesl::FeslDateTime date; void FUN_0043A510(); };
struct Range;
struct Pair { void* first; bool second; };
struct FUN_004408B0_Obj { Pair FUN_004408B0(const Range*); };
struct FUN_00440D80_Obj { char pad0[0x40]; FUN_004408B0_Obj tree; void FUN_00440D80(const Fesl::FeslDateTime&); };
// Copies a date-time record into the keyed collection.
// FUNCTION: 0x00440D80
void FUN_00440D80_Obj::FUN_00440D80(const Fesl::FeslDateTime& value) {
 Physics::MemoryReadStream a;
 Physics::MemoryReadStream* p = a.vfunction8("EASTL basic_string");
 const char* s = (const char*)value.unk3C;
 FeslBuffer key;
 key.begin = 0; key.current = 0; key.end = 0;
 key.alloc.vfunction8((const char*)p);
 key.FUN_00433270(s, s + strlen(s));
 FeslRecord record;
 record.buffer.begin = 0; record.buffer.current = 0; record.buffer.end = 0;
 record.buffer.alloc.vfunction8((const char*)&key.alloc);
 record.buffer.FUN_00433270(key.begin, key.current);
 record.date.FUN_0043C3A0(value);
 tree.FUN_004408B0((const Range*)&record);
 record.FUN_0043A510();
 int size = key.end - key.begin;
 if (size > 1 && key.begin) ((void (__thiscall *)(Physics::MemoryReadStream*, void*, int))FUN_0041CEC0)(&key.alloc, key.begin, size);
}


