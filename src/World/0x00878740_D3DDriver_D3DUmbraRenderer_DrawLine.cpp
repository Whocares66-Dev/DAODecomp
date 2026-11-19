#include <windows.h>

namespace Math {
struct VectorUA4f {
    float x, y, z, w;
    VectorUA4f(const void* src);
};
}

namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

struct Vec4 {
    float x, y, z, w;
};

__declspec(align(16)) struct DebugLine {
    Vec4 from;
    Vec4 to;
    unsigned int c0;
    unsigned int c1;
    unsigned int c2;
    unsigned int c3;
};

namespace D3DDriver {
class D3DUmbraRenderer {
public:
    virtual void vf0();
    virtual bool CreateQuery(unsigned int key);
    virtual void DestroyQuery(unsigned int key);
    virtual void BeginQuery(unsigned int key);
    virtual int EndQuery(unsigned int key);
    virtual void GetQueryResult();
    virtual void BeginBatch();
    virtual void EndBatch();
    virtual void DrawQuery(void* query);
    virtual void SetCamera(void* unused, void* projection, void* eye, void* target, void* up);
    virtual void DrawLine(void* from, void* to, void* color);
    virtual void FlushLines();

    void* device;
    void* vertexDeclaration;
    char pad0[0x30];
    std::vector<DebugLine> debugLines;
};
}

// FUNCTION: 0x00878740
void D3DDriver::D3DUmbraRenderer::DrawLine(void* from, void* to, void* color)
{
    Vec4 tmp;
    DebugLine line;
    *(float*)&line.c0 = 0.0f;
    *(float*)&line.c1 = 0.0f;
    *(float*)&line.c2 = 0.0f;
    *(float*)&line.c3 = 0.0f;
    tmp.x = ((float*)from)[0];
    tmp.y = ((float*)from)[1];
    tmp.z = ((float*)from)[2];
    tmp.w = 1.0f;
    ((Math::VectorUA4f*)&line.from)->Math::VectorUA4f::VectorUA4f(&tmp);
    tmp.x = ((float*)to)[0];
    tmp.y = ((float*)to)[1];
    tmp.z = ((float*)to)[2];
    tmp.w = 1.0f;
    ((Math::VectorUA4f*)&line.to)->Math::VectorUA4f::VectorUA4f(&tmp);
    line.c0 = ((unsigned*)color)[0];
    line.c1 = ((unsigned*)color)[1];
    line.c2 = ((unsigned*)color)[2];
    line.c3 = ((unsigned*)color)[3];
    debugLines.push_back(line);
}
