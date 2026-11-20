#include <windows.h>

namespace D3DDriver {

struct ShaderMember {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
};

}

extern D3DDriver::ShaderMember DAT_00C3A0E0;

namespace D3DDriver {

typedef unsigned Arg1;
__forceinline unsigned Keep(unsigned x) { return x; }

struct MemberVector {
    ShaderMember* begin;
    ShaderMember* end;

    __forceinline unsigned size() const {
        if (begin == 0) {
            return 0;
        }
        return (unsigned)(end - begin);
    }

    __forceinline ShaderMember& at(unsigned i) {
        if (begin == 0 || i >= size()) {
            return DAT_00C3A0E0;
        }
        return ((ShaderMember* volatile&)begin)[i];
    }
};

class ShaderParameter {
public:
    int PackMember(void* dst, Arg1* a, int b, int c, int d, unsigned* e, int f);
    char pad0[0x40];
    MemberVector members;

    void* PackData(Arg1 param_1, unsigned param_2, unsigned* param_3);
};

}

// FUNCTION: 0x00871690
void* D3DDriver::ShaderParameter::PackData(Arg1 param_1, unsigned param_2, unsigned* param_3)
{
    static int s_packBuffer[256 * 4];
    (volatile unsigned&)param_1 = param_1;
    *param_3 = 0;
    unsigned i = (1 < members.size());
    while (i < members.size()) {
        ShaderMember& e = members.at(i);
        *param_3 += PackMember((char*)s_packBuffer + *param_3 * 16, (Arg1*)&param_1,
                               e.fc, e.f10, e.f14, &param_2, e.f0);
        if (param_2 <= 0) {
            break;
        }
        ++i;
    }
    return s_packBuffer;
}
