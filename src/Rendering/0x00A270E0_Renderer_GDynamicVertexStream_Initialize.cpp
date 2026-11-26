#include "GraphicsStructures/VertexElement.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Math { struct Vector4f { int a,b,c,d; }; }
namespace D3DDriver { struct D3DStateChange { int a,b,c,d; }; }
namespace Renderer { struct VertexStream; }
namespace ECBase { template<class T> struct ECDynArray { static Math::Vector4f s_default; }; }
namespace std {
template<class T> class vector { public:
 int proxy; T* first; T* last; T* end;
 vector(unsigned int); void resize(unsigned int); __declspec(nothrow) void _Tidy();
 ~vector() { _Tidy(); }
 T& at0() { if (!first || (last-first)==0) return *(T*)&ECBase::ECDynArray<Renderer::VertexStream>::s_default; if ((unsigned)(last-first)<=0) _invalid_parameter_noinfo(); return *first; }
};
}
namespace Graphics { class GraphicsDriver { public:
 virtual void v0();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual void v5();
 virtual void v6();
 virtual void v7();
 virtual void v8();
 virtual void v9();
 virtual void v10();
 virtual void v11();
 virtual void v12();
 virtual void v13();
 virtual void v14();
 virtual void v15();
 virtual void v16();
 virtual void v17();
 virtual void v18();
 virtual void v19();
 virtual void v20();
 virtual int CreateVertexStream(int,int,int,int,int,int);
 virtual int CreateIndexStream(int,int,int,int);
 virtual void v23();
 virtual int CreateIndexedBatch(int,void*,int,int,int,int,int,void*,int,int,int);
 virtual void v25();
 virtual int CreateBatchWithPrimitive(void*,int,int,int,int,void*,int);
}; }
namespace D3DDriver { class D3DGraphicsDriverManager { public:
 virtual void v0();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual void v5();
 virtual void v6();
 virtual Graphics::GraphicsDriver* GetDriver(); static D3DGraphicsDriverManager* Get(); }; }
namespace Renderer { class GDynamicVertexStream { public:
 char pad0[0x24]; int unk24,unk28,unk2c,unk30,unk34,unk38,unk3c,unk40,unk44,unk48,unk4c,unk50,unk54,unk58,unk5c,unk60,unk64,unk68,unk6c,unk70,unk74,unk78,unk7c,unk80,unk84; unsigned char unk88,unk89; char pad8a[2]; int unk8c,unk90,unk94,unk98,unk9c,unka0,unka4,unka8,unkac,unkb0;
 bool Initialize(); }; }
// FUNCTION: 0x00A270E0
bool Renderer::GDynamicVertexStream::Initialize() {
 unk78=0xc0000; unk7c=0x30000;
 Graphics::GraphicsDriver* driver=D3DDriver::D3DGraphicsDriverManager::Get()->GetDriver();
 unk24=driver->CreateVertexStream(0,unk78,3,1,0,0);
 unk28=driver->CreateIndexStream(0,unk7c,3,0);
 std::vector<Math::Vector4f> streams(0);
 ((std::vector<D3DDriver::D3DStateChange>&)streams).resize(1);
 streams.at0().c=0; streams.at0().b=0; streams.at0().a=unk24;
 GraphicsStructures::VertexElement elems[4];
 elems[0].unk4=0; elems[0].stream=0; elems[0].unk8=6; elems[0].usage=0; elems[0].usageIndex=0; elems[1].stream=-1;
 streams.at0().d=4; unk58=4;
 std::vector<Math::Vector4f> empty(0);
 unk68=driver->CreateIndexedBatch(0,&empty,3,0,0,0,0,elems,128,0,1);
 unk34=driver->CreateIndexedBatch(unk28,&streams,3,0,0,0,0,elems,128,0,1);
 unk44=driver->CreateBatchWithPrimitive(&streams,3,0,0,0,elems,1);
 unk54=driver->CreateBatchWithPrimitive(&streams,1,4,0,0,elems,1);
 elems[0].unk4=0; elems[0].stream=0; elems[0].unk8=1; elems[0].usage=0; elems[0].usageIndex=0;
 elems[1].unk4=8; elems[1].stream=0; elems[1].unk8=1; elems[1].usage=5; elems[1].usageIndex=0;
 elems[2].unk4=16; elems[2].stream=0; elems[2].unk8=8; elems[2].usage=10; elems[2].usageIndex=0; elems[3].stream=-1;
 streams.at0().d=20; unk5c=20;
 unk48=driver->CreateBatchWithPrimitive(&streams,1,0,0,0,elems,1);
 unk6c=0; unk38=0;
 elems[0].unk4=0; elems[0].stream=0; elems[0].unk8=6; elems[0].usage=0; elems[0].usageIndex=0;
 elems[1].unk4=4; elems[1].stream=0; elems[1].unk8=8; elems[1].usage=10; elems[1].usageIndex=0; elems[2].stream=-1;
 streams.at0().d=8; unk60=8;
 unk70=driver->CreateIndexedBatch(0,&empty,3,0,0,0,0,elems,128,0,1);
 unk3c=driver->CreateIndexedBatch(unk28,&streams,3,0,0,0,0,elems,128,0,1);
 unk4c=driver->CreateBatchWithPrimitive(&streams,3,0,0,0,elems,1);
 elems[0].unk4=0; elems[0].stream=0; elems[0].unk8=6; elems[0].usage=0; elems[0].usageIndex=0;
 elems[1].unk4=4; elems[1].stream=0; elems[1].unk8=8; elems[1].usage=10; elems[1].usageIndex=0;
 elems[2].unk4=8; elems[2].stream=0; elems[2].unk8=8; elems[2].usage=5; elems[2].usageIndex=0; elems[3].stream=-1;
 streams.at0().d=12; unk64=12;
 unk74=driver->CreateIndexedBatch(0,&empty,3,0,0,0,0,elems,128,0,1);
 unk40=driver->CreateIndexedBatch(unk28,&streams,3,0,0,0,0,elems,128,0,1);
 unk50=driver->CreateBatchWithPrimitive(&streams,3,0,0,0,elems,1);
 unk80=0; unk84=0; unk88=0; unk89=0; unk8c=0; unk90=0; unk94=0; unkac=0; unkb0=0;
 return true;
}

