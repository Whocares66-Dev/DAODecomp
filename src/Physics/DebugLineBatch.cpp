#include "Physics/DebugLineBatch.h"
#include "MaterialObjectRef.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include <string.h>
#include "Graphics/GraphicsDriver.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <windows.h>

typedef void* (__thiscall *MapFn)(void* self, void* vb, unsigned offset, unsigned size, unsigned flags);

typedef void (__thiscall *UnmapFn)(void* self, void* vb);

typedef void (__thiscall *SizeFn)(void* self, unsigned n);

typedef void (__thiscall *DrawFn)(void* self, void* decl, void* context, int flags);

extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned count);

static __forceinline bool SelectSemanticNamed(MaterialObjectRef* m, const ECBase::ECString& name) { return m->SelectSemantic((void*)&name); }

namespace GraphicsStructures {
unsigned int __cdecl GetVertexStride(void* elements);
}


// From src/Physics/0x0053BA50_Physics_DebugLineBatch_Clear.cpp
// FUNCTION: 0x0053BA50
void Physics::DebugLineBatch::Clear()
{
    this->usedLines = 0;
}

// From src/Physics/0x0053BA60_Physics_DebugLineBatch_Draw.cpp
// FUNCTION: 0x0053BA60
void Physics::DebugLineBatch::Draw(void* materialInstance, void* context)
{
    if (usedLines != 0) {
        unsigned int count = vertexStride * usedLines * 2;
        void* dst = ((MapFn)(*(int**)device)[0x158 / 4])(device, vertexBuffer, 0, count, 1);
        memcpy(dst, cpuBuffer, count);
        ((UnmapFn)(*(int**)device)[0x15c / 4])(device, vertexBuffer);
        unsigned int lines = usedLines * 2;
        SelectSemanticNamed((MaterialObjectRef*)materialInstance, L"Default");
        ((SizeFn)(*(int**)vertexDeclaration)[2])(vertexDeclaration, lines);
        ((DrawFn)(*(int**)materialInstance)[2])(materialInstance, vertexDeclaration, context, 1);
    }
}

// From src/Physics/0x0053BB40_Physics_DebugLineBatch_GrowBuffer.cpp
// FUNCTION: 0x0053BB40
void Physics::DebugLineBatch::GrowBuffer(unsigned int count)
{
    if (count > usedLines) {
        unsigned int bytes = (unsigned int)((float)(vertexStride * count * 2) * 1.4140000343322754);
        void* dst = ::operator new(bytes);
        if (usedLines > 0)
            memcpy(dst, cpuBuffer, vertexStride * usedLines * 2);
        ::operator delete(cpuBuffer);
        bufferBytes = bytes;
        cpuBuffer = dst;
    }
}

// From src/Physics/0x0053BC10_Physics_DebugLineBatch_DebugLineBatch.cpp
// FUNCTION: 0x0053BC10
Physics::DebugLineBatch::DebugLineBatch(Graphics::GraphicsDriver* driver) : mutex(true, 0)
{
    usedLines = 0;
    device = driver;
    GraphicsStructures::VertexElement elems[3];
    FillVertexElements(elems);
    vertexStride = GraphicsStructures::GetVertexStride(elems);
    bufferBytes = vertexStride * 5000;
    cpuBuffer = ::operator new(bufferBytes);
    vertexBuffer = driver->CreateVertexStream(0, bufferBytes, 3, 1, false, false);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> vec(0);
    ((Renderer::VertexStreamList*)this)->AddStream((unsigned int)vertexBuffer, vertexStride, &vec);
    vertexDeclaration = device->CreateBatchWithPrimitive(&vec, 5000, 3, 0, 0, (int)elems, 1);
}

// From src/Physics/0x0053BD30_Physics_DebugLineBatch_Get.cpp
// FUNCTION: 0x0053BD30
Physics::DebugLineBatch* Physics::DebugLineBatch::Get()
{
    if (s_instance == 0) {
        DebugLineBatch* p = new DebugLineBatch(
            D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        s_instance = p;
    }
    return s_instance;
}
