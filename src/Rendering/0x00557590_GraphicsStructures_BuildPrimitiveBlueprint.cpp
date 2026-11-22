// Load compiler intrinsics before the Windows SDK declarations.
#include <intrin.h>
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#define wstring VerifiedWString
#include "ECBase/ECString.h"
#undef wstring
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// Preserve the original out-of-line string calls with the verified representation.
namespace std {
class wstring : public VerifiedWString {
public:
 wstring(); wstring(const wchar_t*); ~wstring();
 wstring& operator=(const wstring&);
};
}
// MeshChunk's opaque legacy string has the same representation as wstring.
#define wstring MeshChunkWideString
#include "GraphicsStructures/MeshChunk.h"
#undef wstring
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<> class vector<unsigned int> {
public:
 int unk0; unsigned* m_begin; unsigned* m_end; unsigned* m_limit;
 struct iterator { vector* container; unsigned* ptr; };
 iterator insert(iterator, const unsigned&);
 __forceinline unsigned size() const { if(m_begin == 0) return 0; return (unsigned)(m_end-m_begin); }
 __forceinline unsigned capacity() const { if(m_begin == 0) return 0; return (unsigned)(m_limit-m_begin); }
 __forceinline void push_back(const unsigned& x, unsigned value) {
  if(size() < capacity()) { unsigned* end=m_end; *end=value; m_end=end+1; }
  else { iterator where={this,m_end}; if(!(m_begin<=m_end)) _invalid_parameter_noinfo(); insert(where,x); }
 }
};
}
namespace Multithreading {
class SynchSafePointerListBase {
public:
 SynchSafePointerListBase(); virtual ~SynchSafePointerListBase(); virtual bool IsUnreferenced();
 int pad[12]; unsigned strongCount;
};
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public: SynchSafePointerList(); virtual ~SynchSafePointerList();
};
}
class DevBase { public: virtual void dv(); };
class DevBuffer : public DevBase, public Graphics::IMemoryFootprint {
public: virtual ~DevBuffer(); virtual void GetMemoryFootprint(int*,int*);
};
namespace GraphicsStructures {
class Mesh : public Multithreading::SynchSafePointerList<Mesh>, public Graphics::IMemoryFootprint {
public:
 Mesh(int); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual ~Mesh();
 virtual void GetMemoryFootprint(int*,int*);
 std::wstring name; int unk24, ownsDeviceBuffers; DevBuffer* deviceBuffer0; DevBuffer* deviceBuffer1;
 int unk34; std::vector<unsigned int> chunks; int unk48[4]; std::vector<unsigned int> field58; int unk68[3];
};
}
#include "GraphicsStructures/VertexElement.h"
#include <new>
#include <intrin.h>
namespace Graphics { class GraphicsDriver { public:
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50();
 virtual DevBuffer* CreateVertexStream(void*,int,int,int,int,int); virtual DevBuffer* CreateIndexStream(void*,int,int,int);
}; }
extern Graphics::GraphicsDriver* g_primitiveGraphicsDriver;
extern bool g_primitiveMaterialNoD, g_primitiveMaterialW;
namespace Multithreading { template<class T> class SynchSafePointer { public: T* p; bool weak; SynchSafePointer(T*); void Release(); ~SynchSafePointer(){Release();} T* Get(); }; }
template<class T> T* Multithreading::SynchSafePointer<T>::Get() { return p; }
namespace std { template<> class vector<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> > { public: int x[4]; void push_back(const Multithreading::SynchSafePointer<GraphicsStructures::Mesh>&); }; }
namespace GraphicsStructures {
class ObjectNodeMeshBlueprint { public: ObjectNodeMeshBlueprint(); char pad0[0xc0]; std::wstring name, name2; char padf8[0x14c-0xf8]; MeshChunk* chunk; int unk150, unk154; std::wstring material; char pad174[0x1d0-0x174]; };
class ObjectBlueprint { public: ObjectBlueprint(int); int unk0,unk4; std::wstring name; std::vector<std::VerifiedWString> names; std::vector<Multithreading::SynchSafePointer<Mesh> > meshes; ObjectNodeMeshBlueprint* node; Graphics::GraphicsDriver* driver; char pad4c[0x20]; int unk6c; char pad70[0x160-0x70]; };
const wchar_t* __cdecl GetPrimitiveMaterial(bool,bool,bool);
struct Vec3 {float x,y,z;}; struct Vertex {float x,y,z,w;};
__forceinline MeshChunk* InitializePrimitiveChunk(MeshChunk* input, Multithreading::SynchSafePointer<Mesh>& mesh, int primitiveCount, int indexCount, int type, int count) {
 MeshChunk* chunk=input;
 ((std::wstring&)chunk->name)=mesh.Get()->name; chunk->vertexSize=16; chunk->unk28=primitiveCount; chunk->indexCount=indexCount; chunk->unk30=type; chunk->indexFormat=0; chunk->unk40=0; chunk->unk44=0; chunk->unk50=0; _ReadWriteBarrier(); chunk->vertexCount=count;
 chunk->vertexElements=new VertexElement[3];
 chunk->vertexElements[0].stream=0; chunk->vertexElements[0].unk4=0; chunk->vertexElements[0].unk8=2; chunk->vertexElements[0].usage=0; chunk->vertexElements[0].usageIndex=0; chunk->vertexElements[0].unk14=0;
 chunk->vertexElements[1].stream=0; chunk->vertexElements[1].unk4=12; chunk->vertexElements[1].unk8=4; chunk->vertexElements[1].usage=10; chunk->vertexElements[1].usageIndex=0; chunk->vertexElements[1].unk14=0; chunk->vertexElements[2].stream=-1;
 mesh.Get()->chunks.push_back((const unsigned&)input,(unsigned)chunk);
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
 ((ECBase::ECString*)&mesh.Get()->name)->Assign(L"Primitive");
 mesh.Get()->unk24=1; mesh.Get()->ownsDeviceBuffers=(int)g_primitiveGraphicsDriver; mesh.Get()->unk48[0]=count*16;
 MeshChunk* chunk=InitializePrimitiveChunk(new MeshChunk,mesh,primitiveCount,indexCount,type,count);
 Multithreading::SynchSafePointer<ObjectBlueprint> result(new ObjectBlueprint(1));
 ObjectNodeMeshBlueprint* node=new ObjectNodeMeshBlueprint;
 node->name=mesh.Get()->name; node->name2=mesh.Get()->name; node->unk150=count; node->chunk=chunk;
 node->material=std::wstring(GetPrimitiveMaterial(g_primitiveMaterialW,g_primitiveMaterialNoD,false));
 result.Get()->name=mesh.Get()->name; std::wstring* meshName=&mesh.Get()->name;
 std::vector<std::VerifiedWString>* names=&result.Get()->names;
 names->push_back(*meshName);
 std::vector<Multithreading::SynchSafePointer<Mesh> >* meshes=&result.Get()->meshes;
 meshes->push_back(mesh); result.Get()->node=node; result.Get()->driver=g_primitiveGraphicsDriver; result.Get()->unk6c=1;
 return result;
}
}





