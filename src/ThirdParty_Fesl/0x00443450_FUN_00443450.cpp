#include <string.h>
namespace Physics { class MemoryReadStream { public: int vfunction8(int); }; }
class FeslState { public: FeslState(); FeslState* FUN_00443450(); int pad[0x39]; int unkE4[4]; int unkF4; Physics::MemoryReadStream stream; };
void FUN_00425500();
// FUNCTION: 0x00443450
FeslState* FeslState::FUN_00443450() {
    FUN_00425500(); Physics::MemoryReadStream local;
    int value = local.vfunction8(0x00ae585c);
    memset(unkE4, 0, 16); unkF4 = 0;
    stream.vfunction8(value);
    unkE4[1] = (int)&unkE4[0]; unkE4[0] = (int)&unkE4[0];
    unkE4[2] = 0; *(unsigned char*)&unkE4[3] = 0; unkF4 = 0; return this; }




