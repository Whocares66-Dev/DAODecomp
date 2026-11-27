#pragma once

namespace Fesl {

// Growable character storage. Allocation site 0x004361C0 uses 0x10 bytes;
// 0x00425AB0 passes this object directly to the release method.
class FeslUnknown_00425940 {
public:
    void FUN_00425940();    // 0x00425940

private:
    char* first;
    char* last;
    char* end;
    char pad0C[4];
};

typedef char FeslUnknown_00425940Size[sizeof(FeslUnknown_00425940) == 0x10 ? 1 : -1];

}
