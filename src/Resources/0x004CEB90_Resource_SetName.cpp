#include "ECBase/ECString.h"


class String {
public:
    ECBase::ECString ToLowerAscii();
};

class Resource {
public:
    ECBase::ECString name;  // +0x0
    char pad0[0x34 - 0x1C];
    int state;          // +0x34
    void SetName(String* n);
};

// FUNCTION: 0x004CEB90
void Resource::SetName(String* n) {
    name = n->ToLowerAscii();
}
