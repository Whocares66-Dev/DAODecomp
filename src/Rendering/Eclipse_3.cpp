#include "Stub.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)

namespace Renderer {
class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void SetWindowRect(int a, int b, int width, int height);
};
}

namespace Console {
class Console {
public:
    static void* Get();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void Print(int value);
};
}

namespace GraphicsStructures {

unsigned int __cdecl GetVertexStride(void*);
}
struct Stream { void* buffer; int a,b; unsigned stride; };
namespace Graphics {
class GraphicsDriver { public:
virtual void vf0();
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void* CreateVertexBuffer(void*, int, int, int, int, int);
virtual void* CreateIndexBuffer(void*, int, int, int);
virtual void vf23();
virtual void* CreateMesh(void*, ECBase::ECDynArray<Stream>*, int,int,int,int,int,GraphicsStructures::VertexElement*,int,int,int);
virtual void vf25();
virtual void vf26();
virtual void DestroyMesh(void*);
}; }

// From src/Rendering/0x00527A70_Eclipse_IGraphicsInternal_SetWindowSize.cpp
// FUNCTION: 0x00527A70
void Eclipse::IGraphicsInternal::SetWindowSize(int width, int height)
{
    this->field50 = width;
    this->field54 = height;
    if (scene58 != 0) {
        if (((Stub*)scene58)->GetDword_0xC0() != 0) {
            Renderer::Renderer* r = (Renderer::Renderer*)((Stub*)scene58)->GetDword_0xC0();
            r->SetWindowRect(0, 0, width, height);
        }
    }
    Console::Console* c = (Console::Console*)Console::Console::Get();
    c->Print(height);
}

// From src/Rendering/0x005297B0_Eclipse_IGraphicsInternal_BuildVignetteMesh.cpp
// FUNCTION: 0x005297B0
void Eclipse::IGraphicsInternal::BuildVignetteMesh() {
 if (vignetteMesh) submitDriver->DestroyMesh(vignetteMesh);
 GraphicsStructures::VertexElement* elements = new GraphicsStructures::VertexElement[3];
 elements[0].unk8=3; elements[0].usage=0; elements[0].unk14=0; elements[0].unk4=0; elements[0].stream=0; elements[0].usageIndex=0;
 elements[1].unk8=1; elements[1].usage=5; elements[1].unk14=0; elements[1].unk4=16; elements[1].stream=0; elements[1].usageIndex=0; elements[2].stream=-1;
 float vertices[48];
 vertices[2] = 0.0f;
 vertices[3] = 1.0f;
 vertices[9] = 1.0f;
 vertices[15] = 1.0f;
 vertices[21] = 1.0f;
 vertices[27] = 1.0f;
 vertices[33] = 1.0f;
 vertices[39] = 1.0f;
 vertices[45] = 1.0f;
 vertices[8] = 0.0f;
 vertices[14] = 0.0f;
 vertices[20] = 0.0f;
 vertices[26] = 0.0f;
 vertices[32] = 0.0f;
 vertices[38] = 0.0f;
 vertices[44] = 0.0f;
 vertices[0] = -1.0f;
 vertices[1] = 1.0f;
 vertices[4] = 0.0f;
 vertices[5] = 0.0f;
 vertices[6] = -0.5f;
 vertices[7] = 1.0f;
 vertices[18] = -0.5f;
 vertices[10] = 1.0f;
 vertices[17] = 1.0f;
 vertices[22] = 1.0f;
 vertices[23] = 1.0f;
 vertices[11] = 0.0f;
 vertices[16] = 0.0f;
 vertices[12] = -1.0f;
 vertices[13] = -1.0f;
 vertices[19] = -1.0f;
 vertices[24] = 0.5f;
 vertices[36] = 0.5f;
 vertices[25] = 1.0f;
 vertices[28] = 1.0f;
 vertices[30] = 1.0f;
 vertices[31] = 1.0f;
 vertices[40] = 1.0f;
 vertices[41] = 1.0f;
 vertices[42] = 1.0f;
 vertices[47] = 1.0f;
 vertices[29] = 0.0f;
 vertices[34] = 0.0f;
 vertices[35] = 0.0f;
 vertices[46] = 0.0f;
 vertices[37] = -1.0f;
 vertices[43] = -1.0f;
 void* vb=directDriver->CreateVertexBuffer(vertices,192,2,1,0,0);
 unsigned short indices[12] = {0,1,2,2,1,3,4,5,6,6,5,7};
 void* ib=directDriver->CreateIndexBuffer(indices,24,2,0);
 Stream stream; stream.a=0; stream.b=0; stream.stride=GraphicsStructures::GetVertexStride(elements); stream.buffer=vb;
 ECBase::ECDynArray<Stream> streams(0); streams.push_back(stream);
 vignetteMesh=directDriver->CreateMesh(ib,&streams,12,0,0,0,0,elements,8,0,0);
}
