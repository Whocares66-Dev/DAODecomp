#include <math.h>
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"

extern int g_primitiveSegments;
extern Graphics::GraphicsDriver* g_primitiveGraphicsDriver;
extern bool g_primitiveMaterialNoD, g_primitiveMaterialW;
namespace GraphicsStructures {
void __cdecl BuildCircleVertices(const float*, float, int, float*);
const wchar_t* GetPrimitiveMaterial(bool, bool, bool);
// FUNCTION: 0x00557B50
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateCapsuleMesh() {
    int rings, vertexCount, triangleCount; float *vertices; unsigned short *indices;
    {
    Math::Vector4f centre; centre.x = 0.0f; centre.y = 0.0f;
    float* center = &centre.x;
    rings = g_primitiveSegments / 2;
    if (rings % 2 == 0) ++rings;
    vertexCount = (rings + 2) * g_primitiveSegments + 2;
    triangleCount = (2 * rings + 2) * g_primitiveSegments;
    vertices = new float[vertexCount * 3];
    indices = new unsigned short[triangleCount * 3];
    float step = (float)(3.1415927410125732 / (rings + 1));
    float angle = step;
    for (int i = 0; i < rings; ++i) {
        float radius = (float)sin(angle);
        center[2] = (float)cos(angle);
        BuildCircleVertices(center, radius, g_primitiveSegments, vertices + i * g_primitiveSegments * 3);
        angle += step;
    }
    vertices[g_primitiveSegments*rings*3] = 0;
    vertices[g_primitiveSegments*rings*3+1] = 0;
    vertices[g_primitiveSegments*rings*3+2] = 1;
    vertices[(g_primitiveSegments*rings+1)*3] = 0;
    vertices[g_primitiveSegments*rings*3+4] = 0;
    vertices[g_primitiveSegments*rings*3+5] = -1;
    center[2] = 0;
    BuildCircleVertices(center, 1, g_primitiveSegments, vertices+(g_primitiveSegments*rings+2)*3);
    center[2] = 1;
    BuildCircleVertices(center, 1, g_primitiveSegments, vertices+(rings*g_primitiveSegments+g_primitiveSegments+2)*3);
    for (int j=0; j<g_primitiveSegments; ++j) {
        indices[j*3]=(unsigned short)j;
        int next = j + 1;
        indices[j*3+1]=next%g_primitiveSegments;
        indices[j*3+2]=rings*g_primitiveSegments;
        for (int k=0;k<rings-1;++k) {
            int row = (unsigned short)k;
            int nextRow = row + 1;
            indices[((k*2+1)*g_primitiveSegments+j*2)*3]=next%g_primitiveSegments+nextRow*g_primitiveSegments;
            indices[((k*2+1)*g_primitiveSegments+j*2)*3+1]=row*g_primitiveSegments+(unsigned short)j;
            indices[((k*2+1)*g_primitiveSegments+j*2)*3+2]=nextRow*g_primitiveSegments+(unsigned short)j;
            indices[((k*2+1)*g_primitiveSegments+1+j*2)*3]=next%g_primitiveSegments+nextRow*g_primitiveSegments;
            indices[((k*2+1)*g_primitiveSegments+j*2)*3+4]=next%g_primitiveSegments+row*g_primitiveSegments;
            indices[((k*2+1)*g_primitiveSegments+j*2)*3+5]=row*g_primitiveSegments+(unsigned short)j;
        }
        indices[((rings*2-1)*g_primitiveSegments+j)*3]=next%g_primitiveSegments+(rings-1)*g_primitiveSegments;
        indices[((rings*2-1)*g_primitiveSegments+j)*3+1]=(rings-1)*g_primitiveSegments+(unsigned short)j;
        indices[((rings*2-1)*g_primitiveSegments+j)*3+2]=rings*g_primitiveSegments+1;
        indices[(g_primitiveSegments*rings+j)*6]=next%g_primitiveSegments+2+(rings+1)*g_primitiveSegments;
        indices[(g_primitiveSegments*rings+j)*6+1]=(rings+1)*g_primitiveSegments+2+(unsigned short)j;
        indices[(g_primitiveSegments*rings+j)*6+2]=rings*g_primitiveSegments+2+(unsigned short)j;
        indices[(g_primitiveSegments*rings+j)*6+3]=next%g_primitiveSegments+2+(rings+1)*g_primitiveSegments;
        indices[(g_primitiveSegments*rings+j)*6+4]=rings*g_primitiveSegments+2+(unsigned short)j;
        indices[(g_primitiveSegments*rings+j)*6+5]=next%g_primitiveSegments+2+rings*g_primitiveSegments;
    }
    }
    float* packed = new float[vertexCount*4];
    union { unsigned color; float f; } colour;
    colour.color = ~0u;
    for(int n=0;n<vertexCount;++n) {
      packed[n*4]=vertices[n*3]; packed[n*4+1]=vertices[n*3+1];
      packed[n*4+2]=vertices[n*3+2]; packed[n*4+3]=colour.f;
    }
    Multithreading::SynchSafePointer<Mesh> mesh(new Mesh((int)g_primitiveGraphicsDriver));
    mesh.Get()->unk34 = 0;
    mesh.Get()->deviceBuffer0 = g_primitiveGraphicsDriver->CreateVertexStream(packed, vertexCount*16, 2, 1, 0, 0);
    mesh.Get()->deviceBuffer1 = g_primitiveGraphicsDriver->CreateIndexStream(indices, triangleCount*6, 2, mesh.Get()->unk34);
    delete[] vertices; delete[] indices; delete[] packed;
    mesh.Get()->name.Assign(L"Primitive");
    mesh.Get()->unk24 = 1;
    mesh.Get()->ownsDeviceBuffers = (int)g_primitiveGraphicsDriver;

    MeshChunk* bottomChunk = new MeshChunk;
    bottomChunk->name = mesh.Get()->name;
    bottomChunk->vertexSize = 16;
    bottomChunk->unk28 = g_primitiveSegments*rings;
    bottomChunk->indexCount = g_primitiveSegments*rings*3;
    bottomChunk->unk30 = 0; bottomChunk->indexFormat = 0;
    bottomChunk->unk40 = 0; bottomChunk->unk44 = 0;
    bottomChunk->unk50 = 0; bottomChunk->vertexCount = vertexCount;
    bottomChunk->vertexElements = new VertexElement[3];
    bottomChunk->vertexElements[0].stream=0;
    bottomChunk->vertexElements[0].unk4=0;
    bottomChunk->vertexElements[0].unk8=2;
    bottomChunk->vertexElements[0].usage=0;
    bottomChunk->vertexElements[0].usageIndex=0;
    bottomChunk->vertexElements[0].unk14=0;
    bottomChunk->vertexElements[1].stream=0;
    bottomChunk->vertexElements[1].unk4=12;
    bottomChunk->vertexElements[1].unk8=4;
    bottomChunk->vertexElements[1].usage=10;
    bottomChunk->vertexElements[1].usageIndex=0;
    bottomChunk->vertexElements[1].unk14=0;
    bottomChunk->vertexElements[2].stream=-1;

    MeshChunk* topChunk;
    {
    topChunk = new MeshChunk;
    
    topChunk->name = mesh.Get()->name;
    topChunk->vertexSize = 16;
    topChunk->unk28 = g_primitiveSegments*rings;
    topChunk->indexCount = g_primitiveSegments*rings*3;
    topChunk->unk30 = 0; topChunk->indexFormat = 0;
    topChunk->unk40 = 0; topChunk->unk44 = 0;
    topChunk->unk50 = g_primitiveSegments*rings*3; topChunk->vertexCount = vertexCount;
    topChunk->vertexElements = new VertexElement[3];
    topChunk->vertexElements[0].stream=0;
    topChunk->vertexElements[0].unk4=0;
    topChunk->vertexElements[0].unk8=2;
    topChunk->vertexElements[0].usage=0;
    topChunk->vertexElements[0].usageIndex=0;
    topChunk->vertexElements[0].unk14=0;
    topChunk->vertexElements[1].stream=0;
    topChunk->vertexElements[1].unk4=12;
    topChunk->vertexElements[1].unk8=4;
    topChunk->vertexElements[1].usage=10;
    topChunk->vertexElements[1].usageIndex=0;
    topChunk->vertexElements[1].unk14=0;
    topChunk->vertexElements[2].stream=-1;
    mesh.Get()->chunks.push_back(topChunk);
    }

    MeshChunk* tubeChunk;
    {
    tubeChunk = new MeshChunk;
    
    tubeChunk->name = mesh.Get()->name;
    tubeChunk->vertexSize = 16;
    tubeChunk->unk28 = g_primitiveSegments*2;
    tubeChunk->indexCount = g_primitiveSegments*6;
    tubeChunk->unk30 = 0; tubeChunk->indexFormat = 0;
    tubeChunk->unk40 = 0; tubeChunk->unk44 = 0;
    tubeChunk->unk50 = g_primitiveSegments*rings*6; tubeChunk->vertexCount = vertexCount;
    tubeChunk->vertexElements = new VertexElement[3];
    tubeChunk->vertexElements[0].stream=0;
    tubeChunk->vertexElements[0].unk4=0;
    tubeChunk->vertexElements[0].unk8=2;
    tubeChunk->vertexElements[0].usage=0;
    tubeChunk->vertexElements[0].usageIndex=0;
    tubeChunk->vertexElements[0].unk14=0;
    tubeChunk->vertexElements[1].stream=0;
    tubeChunk->vertexElements[1].unk4=12;
    tubeChunk->vertexElements[1].unk8=4;
    tubeChunk->vertexElements[1].usage=10;
    tubeChunk->vertexElements[1].usageIndex=0;
    tubeChunk->vertexElements[1].unk14=0;
    tubeChunk->vertexElements[2].stream=-1;
    mesh.Get()->chunks.push_back(tubeChunk);
    }
    Multithreading::SynchSafePointer<ObjectBlueprint> result(new ObjectBlueprint);
    ObjectNodeMeshBlueprint* bottom = new ObjectNodeMeshBlueprint;
    bottom->name.Assign(L"Bottom");
    bottom->name2.Assign(L"Bottom");
    bottom->boundingShape = bottomChunk; bottom->vertexCount=vertexCount;
    bottom->name158=ECBase::ECString(GetPrimitiveMaterial(g_primitiveMaterialW,g_primitiveMaterialNoD,false));
    { Math::Vector4f translation;
    translation.x=0.0f; translation.y=0.0f; translation.z=1.0f;
    bottom->translation.v = translation.v; }
    ObjectNodeMeshBlueprint* top = new ObjectNodeMeshBlueprint;
    top->name.Assign(L"Top");
    top->name2.Assign(L"Top");
    top->boundingShape = topChunk; top->vertexCount=vertexCount;
    top->name158=ECBase::ECString(GetPrimitiveMaterial(g_primitiveMaterialW,g_primitiveMaterialNoD,false));
    ObjectNodeMeshBlueprint* tube = new ObjectNodeMeshBlueprint;
    tube->name.Assign(L"Tube");
    tube->name2.Assign(L"Tube");
    tube->vertexCount=vertexCount; tube->boundingShape = tubeChunk;
    tube->name158=ECBase::ECString(GetPrimitiveMaterial(g_primitiveMaterialW,g_primitiveMaterialNoD,false));
    ObjectNodeMeshBlueprint* root = new ObjectNodeMeshBlueprint;
    root->name.Assign(L"Root");
    root->boundingShape=0; root->vertexCount=0;
    root->children.push_back(bottom);
    root->children.push_back(top);
    root->children.push_back(tube);
    result.Get()->name=mesh.Get()->name;
    const ECBase::ECString& meshName=mesh.Get()->name;
    std::vector<ECBase::ECString>* meshNames = &result.Get()->meshNames;
    meshNames->push_back(meshName);
    std::vector<Multithreading::SynchSafePointer<Mesh> >* meshes = &result.Get()->meshes;
    meshes->push_back(mesh);
    result.Get()->rootNodeBlueprint=root;
    result.Get()->readerWord=reinterpret_cast<unsigned>(g_primitiveGraphicsDriver);
    result.Get()->unk6C=1;
    return result;
}

}
