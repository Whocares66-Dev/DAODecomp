// the list base first: its holders array of SynchSafePointer<void>* instantiates its vector before the unit's other
// templates; included later, the extra temporaries shift this function's scheduling (two instructions swap)
#include "Multithreading/SynchSafePointerListBase.h"
#include "dao_vc8_intrin.h"
#include <xmmintrin.h>
#include <new>
#include "ECBase/ECString.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/VertexElement.h"

// Out of line in the exe (0x0040AB40, 0x00517700). The chunk vector's insert (0x004AC010, folded with the other
// pointer vectors') is instantiated in this unit as well, so its body is visible here.
template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString&);
template<> void std::vector<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::push_back(const Multithreading::SynchSafePointer<GraphicsStructures::Mesh>&);

namespace Graphics { class GraphicsDriver { public:
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50();
 virtual Graphics::RenderStream* CreateVertexStream(void*,int,int,int,int,int); virtual Graphics::RenderStream* CreateIndexStream(void*,int,int,int);
}; }
extern Graphics::GraphicsDriver* g_primitiveGraphicsDriver;
extern bool g_primitiveMaterialNoD, g_primitiveMaterialW;
namespace GraphicsStructures {
class ObjectNodeMeshBlueprint { public: ObjectNodeMeshBlueprint(); char pad0[0xc0]; ECBase::ECString name, name2; char padf8[0x14c-0xf8]; MeshChunk* chunk; int unk150, unk154; ECBase::ECString material; char pad174[0x1d0-0x174]; };
const wchar_t* __cdecl GetPrimitiveMaterial(bool,bool,bool);
struct Vec3 {float x,y,z;}; struct Vertex {float x,y,z,w;};
// FUNCTION: 0x00557590
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl BuildPrimitiveBlueprint(int type, Vec3* positions, float* values, int count, unsigned short* indices, int indexCount) {

 int primitiveCount = 0;
 Vertex* vertices=(Vertex*)new float[count*4];
 for(int i=0;i<count;++i) {vertices[i].x=positions[i].x; vertices[i].y=positions[i].y; vertices[i].z=positions[i].z; vertices[i].w=values[i]; }
 switch(type){case 0: primitiveCount=indexCount/3; break; case 1: case 2: primitiveCount=indexCount-2; break; case 3: primitiveCount=indexCount/2; break; case 4: primitiveCount=indexCount-1; break; case 5: primitiveCount=indexCount; break;}
 Multithreading::SynchSafePointer<Mesh> mesh(new Mesh((int)g_primitiveGraphicsDriver));
 mesh.Get()->unk34=0;
 mesh.Get()->deviceBuffer0=g_primitiveGraphicsDriver->CreateVertexStream(vertices,count*16,2,1,0,0);
 if(indices && indexCount>0) mesh.Get()->deviceBuffer1=g_primitiveGraphicsDriver->CreateIndexStream(indices,indexCount*2,2,mesh.Get()->unk34); else mesh.Get()->deviceBuffer1=0;
 delete[] (float*)vertices;
 mesh.Get()->name.Assign(L"Primitive");
 mesh.Get()->unk24=1; mesh.Get()->ownsDeviceBuffers=(int)g_primitiveGraphicsDriver; mesh.Get()->unk48[0]=count*16;
 MeshChunk* chunk = new MeshChunk;
 chunk->name = mesh.Get()->name;
 chunk->vertexSize=16; chunk->unk28=primitiveCount; chunk->indexCount=indexCount; chunk->unk30=type; chunk->indexFormat=0; chunk->unk40=0; chunk->unk44=0; chunk->unk50=0; _ReadWriteBarrier(); chunk->vertexCount=count;
 chunk->vertexElements=new VertexElement[3];
 chunk->vertexElements[0].stream=0; chunk->vertexElements[0].unk4=0; chunk->vertexElements[0].unk8=2; chunk->vertexElements[0].usage=0; chunk->vertexElements[0].usageIndex=0; chunk->vertexElements[0].unk14=0;
 chunk->vertexElements[1].stream=0; chunk->vertexElements[1].unk4=12; chunk->vertexElements[1].unk8=4; chunk->vertexElements[1].usage=10; chunk->vertexElements[1].usageIndex=0; chunk->vertexElements[1].unk14=0; chunk->vertexElements[2].stream=-1;
 mesh.Get()->chunks.push_back(chunk);
 Multithreading::SynchSafePointer<ObjectBlueprint> result(new ObjectBlueprint);
 ObjectNodeMeshBlueprint* node=new ObjectNodeMeshBlueprint;
 node->name=mesh.Get()->name; node->name2=mesh.Get()->name; node->unk150=count; node->chunk=chunk;
 node->material = ECBase::ECString(GetPrimitiveMaterial(g_primitiveMaterialW, g_primitiveMaterialNoD, false));
 result.Get()->name = mesh.Get()->name;
 const ECBase::ECString& meshName = mesh.Get()->name;
 ECBase::ECDynArray<ECBase::ECString>& names = result.Get()->meshNames;
 names.push_back(meshName);
 ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> >* meshes=&result.Get()->meshes;
 meshes->push_back(mesh); result.Get()->rootNodeBlueprint=reinterpret_cast<ObjectNodeBlueprint*>(node); result.Get()->readerWord=reinterpret_cast<unsigned>(g_primitiveGraphicsDriver); result.Get()->unk6C=1;
 return result;
}
}





