// Candidate for 0x0043F250 FUN_0043F250. Check: python tools/daocheck.py <this file>

// Stand-in for the 0x64-byte records this loop walks.
struct FeslTail10 {
    int unk0;
    void FUN_0043CE70();
};

struct FeslMid0C {
    int unk0;
    void FUN_0041CEC0(void* p, int unused);
};

struct FeslRecord {
    char* first;        // +0x00
    int unk04;          // +0x04
    char* last;         // +0x08
    FeslMid0C mid;      // +0x0C
    FeslTail10 tail;    // +0x10
    char pad[0x64 - 0x14];
};

// Walks [begin, end) of 0x64-byte records: runs the tail's method on each, then frees
// the record's buffer through its FESL allocator when it holds more than one byte.
// FUNCTION: 0x0043F250
void __stdcall FUN_0043F250(FeslRecord* begin, FeslRecord* end)
{
    if (begin < end) {
        do {
            begin->tail.FUN_0043CE70();
            char* buf = begin->first;
            int size = begin->last - buf;
            if (size > 1 && buf != 0)
                begin->mid.FUN_0041CEC0(buf, size);
            begin = begin + 1;
        } while (begin < end);
    }
}
