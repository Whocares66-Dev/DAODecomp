#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
#include "Graphics/Batch.h"  // verified class header (tools/adopt.py)
#include <windows.h>

namespace D3DDriver {
class D3DBatchIndex {
public:
    char pad0[0x78];
    int unk78;
    int GetVertexCount();
};
}

namespace D3DDriver {


class VertexDeclaration {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6(D3DStateCache* cache);
};

class D3DBatch : public Graphics::Batch {
public:
    VertexDeclaration* vertexDeclaration;   // +0x1C
    char pad1[0x40];
    unsigned firstVertex;                   // +0x60
    unsigned primitiveCount;                // +0x64

    void BindVertexStreams(D3DStateCache* a, unsigned b, unsigned c, unsigned d, unsigned e);
    virtual void Draw(D3DStateCache* cache, unsigned a2, unsigned a3, unsigned a4, unsigned a5);
    virtual int vf40();
};
}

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

// From src/Rendering/0x00870880_D3DDriver_D3DBatchIndex_GetVertexCount.cpp
// FUNCTION: 0x00870880
int D3DDriver::D3DBatchIndex::GetVertexCount()
{
    return unk78;
}

// From src/Rendering/0x00870D40_D3DDriver_D3DBatch_Draw.cpp
// FUNCTION: 0x00870D40
void D3DDriver::D3DBatch::Draw(D3DStateCache* cache, unsigned a2, unsigned a3, unsigned a4, unsigned a5)
{
    BindVertexStreams(cache, a2, a3, a4, a5);
    vertexDeclaration->s6(cache);
    cache->DrawPrimitive(vf40(), firstVertex, primitiveCount);
}

// From src/Rendering/0x00871690_D3DDriver_ShaderParameter_PackData.cpp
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
