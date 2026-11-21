#include "MaterialObjectRef.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Physics {
class DebugLineBatch {
public:
    int pad0[0x20 / 4];
    unsigned int vertexStride;     // +0x20
    void* vertexBuffer;            // +0x24
    int pad1;                      // +0x28
    void* cpuBuffer;               // +0x2c
    void* device;                  // +0x30
    void* vertexDeclaration;       // +0x34
    unsigned int usedLines;        // +0x38
    void Draw(void* materialInstance, void* context);
};
}



typedef void* (__thiscall *MapFn)(void* self, void* vb, unsigned offset, unsigned size, unsigned flags);
typedef void (__thiscall *UnmapFn)(void* self, void* vb);
typedef void (__thiscall *SizeFn)(void* self, unsigned n);
typedef void (__thiscall *DrawFn)(void* self, void* decl, void* context, int flags);

extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned count);

// FUNCTION: 0x0053BA60
void Physics::DebugLineBatch::Draw(void* materialInstance, void* context)
{
    if (usedLines != 0) {
        unsigned int count = vertexStride * usedLines * 2;
        void* dst = ((MapFn)(*(int**)device)[0x158 / 4])(device, vertexBuffer, 0, count, 1);
        memcpy(dst, cpuBuffer, count);
        ((UnmapFn)(*(int**)device)[0x15c / 4])(device, vertexBuffer);
        unsigned int lines = usedLines * 2;
        {
            std::wstring name(L"Default");
            ((MaterialObjectRef*)materialInstance)->SelectSemantic(&name);
        }
        ((SizeFn)(*(int**)vertexDeclaration)[2])(vertexDeclaration, lines);
        ((DrawFn)(*(int**)materialInstance)[2])(materialInstance, vertexDeclaration, context, 1);
    }
}
