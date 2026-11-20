namespace Physics {
struct MemoryReadStream {
    void vfunction8(const char* data);
};
}

namespace Fesl {
struct FeslDateTime {
    int data[3];
    FeslDateTime(const FeslDateTime& other);
};
}

struct FeslBuffer {
    char* begin;
    char* current;
    char* end;
    void FUN_00433270(const char* first, const char* last);
};

struct FUN_0043CB30_Obj : FeslBuffer {
    Physics::MemoryReadStream stream;
    Fesl::FeslDateTime dateTime;
    FUN_0043CB30_Obj* FUN_0043CB30(const FUN_0043CB30_Obj& other);
};

// Initializes a buffer, stream and date-time from another FESL record.
// FUNCTION: 0x0043CB30
FUN_0043CB30_Obj* FUN_0043CB30_Obj::FUN_0043CB30(const FUN_0043CB30_Obj& other) {
    begin = 0;
    current = 0;
    end = 0;
    stream.vfunction8((const char*)&other.stream);
    FUN_00433270(other.begin, other.current);
    dateTime.FeslDateTime::FeslDateTime(other.dateTime);
    return this;
}
