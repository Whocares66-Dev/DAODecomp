#include <string.h>
namespace Physics { struct MemoryReadStream { char* vfunction8(const char*); }; }
// The callers at 00433849, 004338BB, 00438EF6 and 0043CFDC pass
// the allocator subobject (buffer + 0xC) in ECX. The allocator ignores this
// pointer, so its earlier free __stdcall definition also matched the callee.
struct FeslAllocator {
    Physics::MemoryReadStream state;
    void FUN_0041CEC0(void*, int);
};
namespace Fesl { struct FeslDateTime { int data[4]; FeslDateTime& operator=(const FeslDateTime&); }; }
struct Input { char pad[0x3c]; char text[0x24]; int a,b; Fesl::FeslDateTime date; };
struct Owner { char pad[0x60]; int a,b; Fesl::FeslDateTime date; Owner* FUN_0043C190(const Input*); };
struct Range { char* first; char* last; };
struct FeslBuffer { char* begin; char* current; char* end; FeslAllocator alloc; void FUN_00433270(const char*,const char*); };
struct Record { Range range; char pad[8]; Owner owner; };
struct Context { char pad[0x40]; Record* first; Record* end; char pad48[8]; unsigned char flag; };
extern Record* __cdecl FUN_004388A0(Record*,Record*, FeslBuffer*, unsigned char);
extern bool __cdecl FUN_00438210(const FeslBuffer*,const Record*);
// Finds a record by the input text and copies its payload.
// FUNCTION: 0x0043CF10
void __fastcall FUN_0043CF10(Context* self, void*, Input* input) {
    Physics::MemoryReadStream tmp;
    char* name = tmp.vfunction8("EASTL basic_string");
    const char* text = input->text;
    FeslBuffer key;
    key.begin = 0; key.current = 0; key.end = 0;
    key.alloc.state.vfunction8(name);
    key.FUN_00433270(text, text + strlen(text));
    Record* end = self->end;
    Record* found = FUN_004388A0(self->first, end, &key, self->flag);
    struct { Record* first; Record* last; } range;
    if (found != end && !FUN_00438210(&key,found)) { range.first=found; range.last=found+1; }
    else { range.first=end; range.last=end; }
    if(range.first!=range.last) end=range.first;
    if (end != self->end) {
        Owner* owner = &end->owner;
        owner->FUN_0043C190(input);
        owner->a = input->a;
        owner->b = input->b;
        owner->date = input->date;
    }
    int size = key.end - key.begin;
    if (size > 1 && key.begin) key.alloc.FUN_0041CEC0(key.begin, size);
}


