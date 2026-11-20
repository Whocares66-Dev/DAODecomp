// Find-or-insert: looks the key up with FUN_004387F0; if it is found returns (node, false),
// otherwise inserts through FUN_0043B260 and returns (new node, true). Returns the pair via a hidden buffer.
#include <windows.h>

struct Range;
struct FUN_00438690_Obj;

struct Pair {
    FUN_00438690_Obj* first;
    bool second;
};

struct FUN_0043B260_Obj {
    FUN_00438690_Obj* FUN_0043B260(FUN_00438690_Obj* pos, const Range* param);
};

bool FUN_00438210(const Range* a, const Range* b);
FUN_00438690_Obj* FUN_004387F0(FUN_00438690_Obj* head, FUN_00438690_Obj* end, const Range* key, unsigned char flag);

struct FUN_0043BFD0_Obj {
    FUN_00438690_Obj* head;   // +0
    FUN_00438690_Obj* end;    // +4
    char pad8[8];
    unsigned char flag10;     // +0x10

    Pair FUN_0043BFD0(const Range* key);
};

// FUNCTION: 0x0043BFD0
Pair FUN_0043BFD0_Obj::FUN_0043BFD0(const Range* key)
{
    Pair r;
    FUN_00438690_Obj* last = end;
    FUN_00438690_Obj* node = FUN_004387F0(head, last, key, flag10);
    if (node != last) {
        if (!FUN_00438210(key, reinterpret_cast<const Range*>(node))) {
            r.first = node;
            r.second = false;
            return r;
        }
    }
    r.first = reinterpret_cast<FUN_0043B260_Obj*>(this)->FUN_0043B260(node, key);
    r.second = true;
    return r;
}
