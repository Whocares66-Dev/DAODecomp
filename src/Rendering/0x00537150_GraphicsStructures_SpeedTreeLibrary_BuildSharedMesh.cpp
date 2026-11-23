#include "GraphicsStructures/Mesh.h"
#include <new>
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}
class MeshName {
public:
    __forceinline MeshName(const wchar_t* text) { value().std::basic_string<wchar_t>::basic_string(text); }
    __forceinline ~MeshName() { value().~basic_string(); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(this); }
private:
    unsigned storage[7];
};
namespace D3DDriver {
class D3DDevice {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
 virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
 virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
 virtual void vf50(); virtual DevBuffer* CreateVertexStream(void*, unsigned, int, int, int, int);
};
class D3DGraphicsDriverManager {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual D3DDevice* vf1C();
 static D3DGraphicsDriverManager* Get();
};
}
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
 SynchSafePointer(void*);
 SynchSafePointer(const SynchSafePointer&);
 void Release();
 ~SynchSafePointer() { Release(); }
 T* Get();
 T* target; unsigned char weak;
};
}
struct VertexBufferBinding { DevBuffer* buffer; unsigned offset; unsigned unk8; unsigned stride; VertexBufferBinding(GraphicsStructures::Mesh* m, unsigned s) : buffer(m->deviceBuffer0), offset(0), unk8(0), stride(s) {} };
namespace std {
template<> class vector<VertexBufferBinding> {
public:
 vector(unsigned);
 void push_back(const VertexBufferBinding&);
 void _Tidy() throw();
 ~vector() { _Tidy(); }
 int pad[4];
};
}
namespace GraphicsStructures { class SpeedTreeModel; }
namespace std {
template<> class vector<GraphicsStructures::SpeedTreeModel*> {
public:
 int unk0; GraphicsStructures::SpeedTreeModel** first; GraphicsStructures::SpeedTreeModel** last; int unkC;
 unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 bool empty() const { return size() == 0; }
 GraphicsStructures::SpeedTreeModel** data() {
  GraphicsStructures::SpeedTreeModel** p = first;
  if(!empty()) {
   if(p > last) _invalid_parameter_noinfo();
   if(p >= last) _invalid_parameter_noinfo();
   return p;
  } return 0;
 }
};
}
namespace GraphicsStructures {
class SpeedTreeModel {
public:
 int pad0[0x1f4/4]; unsigned unk1F4;
 int pad1[(0x3b4-0x1f8)/4]; unsigned unk3B4;
 int pad2[(0x574-0x3b8)/4]; unsigned unk574;
 int pad3[(0x734-0x578)/4]; unsigned unk734;
 int pad4[(0x8f4-0x738)/4]; unsigned unk8F4;
 unsigned GetVertexCount(int kind);
 void FillVertexBuffer(void*, int);
 void BuildIndexBuffers(void*, unsigned, unsigned);
 void ReleaseGeometry(unsigned);
};
unsigned SpeedTreeModel::GetVertexCount(int kind) {
 switch(kind) {case 1:return unk1F4; case 2:return unk3B4; case 4:return unk574; case 8:return unk734; case 0x100:return unk8F4;} return 0;
}
class SpeedTreeLibrary {
public:
 Multithreading::SynchSafePointer<Mesh> BuildSharedMesh(unsigned kind, unsigned vertexCount, unsigned stride, std::vector<SpeedTreeModel*>* models);
};
}
class Stub { public: void SetDword_0x2c(DevBuffer*); };

// FUNCTION: 0x00537150
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::SpeedTreeLibrary::BuildSharedMesh(unsigned kind, unsigned vertexCount, unsigned stride, std::vector<SpeedTreeModel*>* models) {
 using namespace Multithreading;

 if(vertexCount == 0) { SynchSafePointer<Mesh> empty(0); return empty; }
 D3DDriver::D3DDevice* driver = D3DDriver::D3DGraphicsDriverManager::Get()->vf1C();
 SynchSafePointer<Mesh> mesh(new Mesh((int)driver));
 void* buffer = operator new(vertexCount * stride);
 unsigned count = models->size();
 SpeedTreeModel** begin = models->data();
 unsigned baseVertex = 0;
 for(unsigned i=0;i<count;++i) {
  begin[i]->FillVertexBuffer((char*)buffer+baseVertex*stride,kind);
  baseVertex += begin[i]->GetVertexCount(kind);
 }
 mesh.Get()->unk34 = 1;
 mesh.Get()->unk24 = 1;
 mesh.Get()->ownsDeviceBuffers = (int)driver;
 {
  MeshName name(L"SpeedTreeMesh");
  Mesh* targetMesh = mesh.Get();
  // The shared Mesh declaration spells the basic_string typedef as a standalone class.
  targetMesh->name = name.value();
 }
 ((Stub*)mesh.Get())->SetDword_0x2c(driver->CreateVertexStream(buffer,vertexCount * stride,2,1,0,0));
 Mesh* targetMesh = mesh.Get();
 const VertexBufferBinding& binding = static_cast<const VertexBufferBinding&>(VertexBufferBinding(targetMesh, stride));
 std::vector<VertexBufferBinding> bindings(0U);
 bindings.push_back(binding);
 baseVertex = 0;
 for(unsigned i=0;i<count;++i) {
  begin[i]->BuildIndexBuffers(&bindings,baseVertex,kind);
  baseVertex += begin[i]->GetVertexCount(kind);
  begin[i]->ReleaseGeometry(kind);
 }
 operator delete(buffer);
 return mesh;
}
