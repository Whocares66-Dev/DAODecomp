#include <string.h>

namespace Physics {
struct MemoryReadStream {
    const char* vfunction8(const char*);
};
}

struct Span {
    char* first;
    char* last;
};

struct Record {
    char* first;
    char* last;
    char pad[0x80];
};

void __stdcall FUN_0041CEC0(void*, int);
bool FUN_00438210(const Span*, const Record*);
Record* FUN_004388A0(Record*, Record*, Span*, unsigned char);

struct FeslBuffer {
    char* first;
    char* last;
    char* end;
    Physics::MemoryReadStream alloc;
    void FUN_00433270(const char*, const char*);
};

struct RecordRange {
    Record* first;
    Record* second;
    __forceinline RecordRange(Record* a, Record* b) : first(a), second(b) {}
};

__forceinline Record* FindRange(Record* const& first, Record* end,
                              Span* const& key, const unsigned char& flag) {
    Record* it = FUN_004388A0(first, end, key, flag);
    RecordRange range(it, it);
    if (it != end && !FUN_00438210(key, it))
        range.second = it + 1;
    return range.first != range.second ? range.first : end;
}

struct FeslLookup {
    char pad[0x40];
    Record* first;
    Record* end;
    char pad48[8];
    unsigned char flag;
    void* FUN_00439AD0(const char*);
};

// Looks up a string key in an ordered collection of records and returns its payload.
// FUNCTION: 0x00439AD0
void* FeslLookup::FUN_00439AD0(const char* key) {
    Physics::MemoryReadStream alloc;
    const char* name = alloc.vfunction8("EASTL basic_string");
    FeslBuffer str;
    str.first = 0;
    str.last = 0;
    str.end = 0;
    str.alloc.vfunction8(name);
    str.FUN_00433270(key, key + strlen(key));

    Record* result = FindRange(first, end, (Span*)&str, flag);
    if (result == end) {
        if (str.end - str.first > 1 && str.first)
            ((void (__thiscall *)(Physics::MemoryReadStream*, void*, int))FUN_0041CEC0)
                (&str.alloc, str.first, str.end - str.first);
        return 0;
    }

    void* ret = (char*)result + 0x10;
    if (str.end - str.first > 1 && str.first)
        ((void (__thiscall *)(Physics::MemoryReadStream*, void*, int))FUN_0041CEC0)
            (&str.alloc, str.first, str.end - str.first);
    return ret;
}
