#include <intrin.h>
namespace Physics {
class MemoryReadStream { public: void vfunction8(const char*) throw(); };
}
namespace Stub { class Stub { public: void NoOp_4(const char*) throw(); }; }
namespace Fesl {
class FeslDateTime { public: FeslDateTime() throw(); int unk04, unk08, unk0C; };
}
struct FeslBaseObj {
    virtual ~FeslBaseObj();
    int unk04, unk08, unk0C;
    char pad10[8];
    char unk18;
    char pad19[0x1F];
    int unk38;
    FeslBaseObj() { _ReadWriteBarrier();
        unk04 = 0;
        unk08 = 0;
        unk0C = 0;
        Physics::MemoryReadStream* s = (Physics::MemoryReadStream*)pad10;
        s->vfunction8("EASTL vector");
        ((Stub::Stub*)s)->NoOp_4("EASTL vector_map");
        unk18 = 0;
        unk38 = 0;
    }
};
namespace Fesl {
class FeslDate : public FeslBaseObj {
public:
    char unk3C;
    char pad3D[0x1F];
    int unk5C, unk60, unk64;
    FeslDateTime dateTime;
    char unk74;
    virtual ~FeslDate();
    FeslDate();
};
}
// FUNCTION: 0x0043A570
Fesl::FeslDate::FeslDate() {
    unk5C = -1;
    unk60 = -1;
    unk3C = 0;
    unk64 = 0;
    unk74 = 0;
}


