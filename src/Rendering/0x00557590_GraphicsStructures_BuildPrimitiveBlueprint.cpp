// the old SynchSafePointerList stand-ins until this unit's target-class views leave fake std (dev/2026-11-24-cluster-SP.md)
#define DAO_SSPL_LEGACY
#include "dao_vc8_intrin.h"
#include "ECMemory/StringAllocator.h"
#include <string>
#include <vector>
#include <xmmintrin.h>

// The material constructor and name assignment call the pool-string implementations.
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > PrimitiveString;
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(const wchar_t*);
template<> PrimitiveString::~basic_string();
template<> PrimitiveString& PrimitiveString::operator=(const PrimitiveString&);
#include "ECBase/ECString.h"

template<> void std::vector<ECBase::PoolString>::push_back(const ECBase::PoolString&);
template<> std::vector<unsigned>::iterator std::vector<unsigned>::insert(iterator, const unsigned&);

// Mesh and MeshChunk call ECString operations on fields their shared headers spell std::wstring.
namespace MeshMemberTypes {
    typedef ECBase::ECString wstring;
    template<class T> class vector : public std::vector<T> {
    public:
        // The in-place append uses the live pointer value. Insert takes its address.
        __forceinline void AppendChunk(const T& address, T value) {
            if (size() < capacity())
                _Mylast = _Ufill(_Mylast, 1, value);
            else
                insert(end(), address);
        }
    };
}
#define std MeshMemberTypes
#include "GraphicsStructures/MeshChunk.h"
#undef std
#include <xutility>
// The verified headers retain independent dependency snapshots.
#define vector HolderVector
#define ECDynArray HolderArray
#define Mutex HolderMutex
#define std HolderTypes
#include "Multithreading/SynchSafePointerListBase.h"
#undef std
#undef Mutex
#undef ECDynArray
#undef vector

#define vector PointerListVector
#define SynchSafePointerListBase PointerListHeaderBase
#define SynchSafePointer PointerListAssignment
#include "Multithreading/SynchSafePointerList.h"
#undef SynchSafePointer
#undef SynchSafePointerListBase
#undef vector

#define SynchSafePointerListBase MeshPointerListBase
#define SynchSafePointerList MeshPointerList
#define std MeshMemberTypes
#include "GraphicsStructures/Mesh.h"
#undef std
#undef SynchSafePointerList
#undef SynchSafePointerListBase
#include "GraphicsStructures/VertexElement.h"
#include <new>
namespace Graphics { class GraphicsDriver { public:
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50();
 virtual DevBuffer* CreateVertexStream(void*,int,int,int,int,int); virtual DevBuffer* CreateIndexStream(void*,int,int,int);
}; }
extern Graphics::GraphicsDriver* g_primitiveGraphicsDriver;
extern bool g_primitiveMaterialNoD, g_primitiveMaterialW;
namespace Multithreading { template<class T> class SynchSafePointer { public: T* p; bool weak; SynchSafePointer(T*); void Release(); ~SynchSafePointer(){Release();} T* Get(); }; }
template<class T> T* Multithreading::SynchSafePointer<T>::Get() { return p; }
template<> void std::vector<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::push_back(const Multithreading::SynchSafePointer<GraphicsStructures::Mesh>&);
namespace GraphicsStructures {
class ObjectNodeMeshBlueprint { public: ObjectNodeMeshBlueprint(); char pad0[0xc0]; ECBase::PoolString name, name2; char padf8[0x14c-0xf8]; MeshChunk* chunk; int unk150, unk154; ECBase::PoolString material; char pad174[0x1d0-0x174]; };
class ObjectBlueprint { public: ObjectBlueprint(int); int unk0,unk4; ECBase::PoolString name; std::vector<ECBase::PoolString> names; std::vector<Multithreading::SynchSafePointer<Mesh> > meshes; ObjectNodeMeshBlueprint* node; Graphics::GraphicsDriver* driver; char pad4c[0x20]; int unk6c; char pad70[0x160-0x70]; };
const wchar_t* __cdecl GetPrimitiveMaterial(bool,bool,bool);
struct Vec3 {float x,y,z;}; struct Vertex {float x,y,z,w;};
__forceinline MeshChunk* InitializePrimitiveChunk(MeshChunk* chunk, Multithreading::SynchSafePointer<Mesh>& mesh, int primitiveCount, int indexCount, int type, int count) {
 const unsigned chunkAddress = reinterpret_cast<unsigned>(chunk);
 chunk->name.textref() = mesh.Get()->name;
 chunk->vertexSize=16; chunk->unk28=primitiveCount; chunk->indexCount=indexCount; chunk->unk30=type; chunk->indexFormat=0; chunk->unk40=0; chunk->unk44=0; chunk->unk50=0; _ReadWriteBarrier(); chunk->vertexCount=count;
 chunk->vertexElements=new VertexElement[3];
 chunk->vertexElements[0].stream=0; chunk->vertexElements[0].unk4=0; chunk->vertexElements[0].unk8=2; chunk->vertexElements[0].usage=0; chunk->vertexElements[0].usageIndex=0; chunk->vertexElements[0].unk14=0;
 chunk->vertexElements[1].stream=0; chunk->vertexElements[1].unk4=12; chunk->vertexElements[1].unk8=4; chunk->vertexElements[1].usage=10; chunk->vertexElements[1].usageIndex=0; chunk->vertexElements[1].unk14=0; chunk->vertexElements[2].stream=-1;
 mesh.Get()->chunks.AppendChunk(chunkAddress, reinterpret_cast<unsigned>(chunk));
 return chunk;
}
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
 MeshChunk* chunk=InitializePrimitiveChunk(new MeshChunk,mesh,primitiveCount,indexCount,type,count);
 Multithreading::SynchSafePointer<ObjectBlueprint> result(new ObjectBlueprint(1));
 ObjectNodeMeshBlueprint* node=new ObjectNodeMeshBlueprint;
 node->name=mesh.Get()->name; node->name2=mesh.Get()->name; node->unk150=count; node->chunk=chunk;
 node->material = ECBase::PoolString(GetPrimitiveMaterial(g_primitiveMaterialW, g_primitiveMaterialNoD, false));
 result.Get()->name = mesh.Get()->name;
 const ECBase::PoolString& meshName = mesh.Get()->name;
 std::vector<ECBase::PoolString>& names = result.Get()->names;
 names.push_back(meshName);
 std::vector<Multithreading::SynchSafePointer<Mesh> >* meshes=&result.Get()->meshes;
 meshes->push_back(mesh); result.Get()->node=node; result.Get()->driver=g_primitiveGraphicsDriver; result.Get()->unk6c=1;
 return result;
}
}





