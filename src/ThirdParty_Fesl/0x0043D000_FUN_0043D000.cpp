#include <string.h>
namespace Physics { struct MemoryReadStream { const char* vfunction8(const char*); void FUN_0041CEC0(void*, int); }; }
struct FeslBuffer { char* first; char* last; char* end; Physics::MemoryReadStream alloc; void FUN_00433270(const char*, const char*); void FUN_0043CF10(void*); };
struct Record { char pad[16]; FeslBuffer value; char rest[68]; };
Record* FUN_00438970(Record*, Record*, FeslBuffer*, unsigned char);
bool FUN_00438210(const FeslBuffer*, const Record*);
struct FeslObject { char pad[0xe0]; Record* first; Record* last; char pad2[8]; unsigned char flag; void FUN_0043D000(void*); };
// Looks up a string key and updates the corresponding record.
// FUNCTION: 0x0043D000
void FeslObject::FUN_0043D000(void* arg) {
    Physics::MemoryReadStream alloc;
    const char* name = alloc.vfunction8("EASTL basic_string");
    const char* s = (const char*)arg + 0x18;
    FeslBuffer key;
    key.first = 0; key.last = 0; key.end = 0;
    key.alloc.vfunction8(name);
    key.FUN_00433270(s, s + strlen(s));
    Record* last = this->last;
    Record* found = FUN_00438970(first, last, &key, flag);
    if (found != last && !FUN_00438210(&key, found)) { Record* end = found; ++end; const Record*& endref = (const Record*&)end; if (found != endref) last = found; }
    if (last != this->last) last->value.FUN_0043CF10(arg);
    int n = key.end - key.first;
    if (n > 1 && key.first) key.alloc.FUN_0041CEC0(key.first, n);
}
