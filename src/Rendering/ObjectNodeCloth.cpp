#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Physics/PhysicsCloth.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <string.h>
#include "ECBase/ECDynArray.h"
#include <algorithm>
#include <functional>
#include <utility>
#include "GraphicsStructures/ObjectNode.h"

class MeshBuffers {
public:
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
};

static __forceinline bool HasParentData(const Physics::PhysicsCloth* cloth)
{
    NxMeshData* m = static_cast<NxMeshData*>(cloth->meshData);
    return m->parentIndicesBegin != 0 || m->numParentIndicesPtr != 0;
}

namespace D3DDriver {
unsigned int __cdecl GetVertexElementTypeSize(int type);
}


typedef std::pair<unsigned int, unsigned int> RangePair;

typedef ECBase::ECDynArray<RangePair> RangeVec;

// FUNCTION: 0x00563550
bool GraphicsStructures::ObjectNodeCloth::SetRestMesh(int unused, MeshChunk* prototype, bool tearable)
{
    restMesh = prototype;
    this->tearable = tearable;
    return true;
}

// FUNCTION: 0x00563570
void GraphicsStructures::ObjectNodeCloth::EnableSimulation()
{
    physicsCloth->ClearStatic();
    simulationEnabled = true;
}

// FUNCTION: 0x00563590
void GraphicsStructures::ObjectNodeCloth::DisableSimulation()
{
    physicsCloth->SetStatic();
    simulationEnabled = false;
}

// FUNCTION: 0x005635B0
void GraphicsStructures::ObjectNodeCloth::SetWindEnabled(bool enabled)
{
    windEnabled = enabled;
    if (!enabled && physicsCloth != 0) {
        physicsCloth->physicsObject->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xc);
        physicsCloth->physicsObject->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xd);
        physicsCloth->physicsObject->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xe);
    }
}

// FUNCTION: 0x00563620
void GraphicsStructures::ObjectNodeCloth::SetWindSpace(int space)
{
    windSpace = space;
}

// FUNCTION: 0x00563720
void GraphicsStructures::ObjectNodeCloth::FreeVertexDeclaration()
{
    if (vertexDeclaration) {
        operator delete(vertexDeclaration);
    }
}

// FUNCTION: 0x00563D60
bool GraphicsStructures::ObjectNodeCloth::CreateRenderBuffers(MeshBuffers* meshData)
{
    ReleaseRenderBuffers();
    if (meshData->f00 != 0 && meshData->f04 != 0 && meshData->f18 != 0 && vertexStride != 0) {
        vertexBuffer = 0;
        indexBuffer = 0;
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
        vertexBuffer = dev->CreateVertexStream(0, meshData->f10 * vertexStride, 3, 1, 0, 0);
        indexBuffer = dev->CreateIndexStream(0, meshData->f20 * 4, 3, 1);
        if (indexBuffer != 0 && vertexBuffer != 0) {
            return true;
        }
        ReleaseRenderBuffers();
    }
    return false;
}

// FUNCTION: 0x005641B0
bool GraphicsStructures::ObjectNodeCloth::CopyParentVertexData()
{
    if (HasParentData(physicsCloth)) {
        NxMeshData* mesh = static_cast<NxMeshData*>(physicsCloth->meshData);
        unsigned int numVertices = *mesh->numVerticesPtr;
        char* dst = static_cast<char*>(workingVertices);
        const unsigned int* parentPtr = static_cast<const unsigned int*>(mesh->parentIndicesBegin) + restVertexCount;
        for (unsigned int v = 0; v < numVertices; ++v) {
            char* src = static_cast<char*>(workingVertices) + (*parentPtr) * vertexStride;
            unsigned int rangeCount = uvRanges.size();
            for (unsigned int i = 0; i < rangeCount; ++i) {
                memcpy(dst + uvRanges[i].first, src + uvRanges[i].first, uvRanges[i].second);
            }
        }
        restVertexCount = numVertices;
    }
    return true;
}

// FUNCTION: 0x00564940
int GraphicsStructures::ObjectNodeCloth::GetKind()
{
    return 10;
}

// FUNCTION: 0x005651F0
void __stdcall GraphicsStructures::ObjectNodeCloth::CollectVertexRanges(void* elements, int* outOffset, void* ranges)
{
    if (outOffset != 0) {
        *outOffset = -1;
    }

    int* elem = (int*)elements;
    RangeVec* vec = (RangeVec*)ranges;
    bool found = false;

    if (*elem != -1) {
        elem += 3;
        do {
            int usage = elem[0];
            if (usage == 3) {
                if (!found) {
                    if (outOffset != 0) {
                        *outOffset = elem[-2];
                    }
                    found = true;
                }
            } else if (usage == 5 && elem[-3] == 0) {
                RangePair pr;
                pr.second = D3DDriver::GetVertexElementTypeSize(elem[-1]);
                pr.first = elem[-2];
                vec->push_back(pr);
            }
            elem += 6;
        } while (elem[-3] != -1);
    }

    if (vec->size() > 0) {
        std::sort(vec->begin(), vec->end(), std::less<RangePair>());
        int count = (int)vec->size();
        for (int i = 0; i < count - 1; ++i) {
            if ((*vec)[i + 1].first == (*vec)[i].first + (*vec)[i].second) {
                (*vec)[i].second += (*vec)[i + 1].second;
                vec->VectorEraseAt(i + 1);
            }
        }
    }
}

// FUNCTION: 0x00565740
void GraphicsStructures::ObjectNodeCloth::CreatePhysicsActors(void* physicsObject)
{
    ObjectNode::CreatePhysicsActors(physicsObject);
    void* meshData = CreateMeshData();
    if (meshData != 0) {
        if (!CreateRenderBuffers((MeshBuffers *)(meshData))) {
            ReleaseMeshData((MeshBuffers *)(meshData));
            return;
        }
        if (!CreateDrawBatch((MeshBuffers *)(meshData))) {
            ReleaseMeshData((MeshBuffers *)(meshData));
            return;
        }
        void** physVt;
        void* bp = blueprint;
        void* sim = ((void*(__thiscall*)(void*))(*(void***)bp)[34])(bp);
        physVt = *(void***)physicsObject;
        void* r = ((void*(__thiscall*)(void*, void*, void*, void*))physVt[7])(physicsObject, *(void**)((char*)sim + 0x188), ((void*(__thiscall*)(void*))(*(void***)this)[10])(this), meshData);
        physicsCloth = (Physics::PhysicsCloth *)(r);
    }
}
