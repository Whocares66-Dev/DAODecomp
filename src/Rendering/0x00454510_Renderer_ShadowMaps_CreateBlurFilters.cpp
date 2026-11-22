// Local copy: packet headers redefine shared classes; corrected string reference arguments.
#include "Renderer/FrameBufferInstruction.h"  // verified class header (tools/adopt.py)
#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring { int pad[7]; public: wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); };
template<class T> struct vector;
template<class T> struct _Vector_iterator {
 const vector<T>* _Mycont; T* _Myptr;
 _Vector_iterator(T* p,const vector<T>* v) { if (!(v != 0 && v->_Myfirst <= p && p <= v->_Mylast)) _invalid_parameter_noinfo(); _Mycont=v; _Myptr=p; }
 T& operator*() const { if (!_Mycont) _invalid_parameter_noinfo(); if (!(_Myptr < _Mycont->_Mylast)) _invalid_parameter_noinfo(); return *_Myptr; }
};
template<class T> struct vector {
 int unk0; T* _Myfirst; T* _Mylast; T* _Myend; static T s_default;
 vector(unsigned); void _Tidy() throw(); ~vector() { _Tidy(); }
 unsigned size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
 bool empty() const { return size() == 0; }
 __forceinline T* data() { if (!empty()) return &*begin(); return 0; }
 _Vector_iterator<T> begin() { return _Vector_iterator<T>(_Myfirst,this); }
 __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return _Myfirst[i]; }
 __forceinline T& operator[](unsigned i) { if (i < size()) return checked(i); return s_default; }
 void push_back(const T&);
};
}
namespace ECBase { class ECString { int pad[1]; public: bool operator!=(const ECString&); }; }
namespace Graphics { class MaterialObjectInstance { public:
 virtual ~MaterialObjectInstance();
 float* GetFloatParameter(void*); float* GetVector4Parameter(void*); void* GetTextureParameter(void*);
 void SetFloatParameter(void*,float*,bool); void SetParameter(void*,float*,int); void SetTextureParameterFromHandle(void*,void*);
}; }
namespace Renderer {

class FrameBufferFilter { public:
 virtual ~FrameBufferFilter();
 float* GetFloatParameter(void*); float* GetVector4Parameter(void*); void* GetTextureParameter(void*);
 float* SetFloatParameter(void*,float); float* SetVector4Parameter(void*,float*); void* SetTextureParameter(const std::wstring&,void*);
 void* FindSemantic(wchar_t*); void Refresh(); void Execute(); FrameBufferFilter(const std::wstring&,const std::wstring&); void AddInstruction(void*);
 union { bool enabled4; bool enabled; }; bool enabled5; char pad6[2]; std::wstring name8;
 std::vector<FrameBufferInstruction*> instructions;
 union { Graphics::MaterialObjectInstance* material34; Graphics::MaterialObjectInstance* material; };
}; }

namespace Renderer {
class FrameBufferStage { public: virtual ~FrameBufferStage(); FrameBufferStage(const std::wstring&,int); void AddFilter(unsigned); char pad[0x34]; };
class FBIAssignFloat32 { public: FBIAssignFloat32(FrameBufferFilter*,const wchar_t*,float); char pad[0x14]; };
class FBIRunSemantic { public: FBIRunSemantic(void*,void*,void*); char pad[0x18]; };
class FBIBindTarget { public: FBIBindTarget(void*,int,int); char pad[0x1c]; };
class FBRenderTargetResource { public: virtual ~FBRenderTargetResource(); virtual bool Create(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void SetFormat(int); char pad[0x28]; int width,height; char pad34[0x24]; int texture; };
class FrameBufferEffect { public: void AddResource(void*); void AddStage(unsigned); };
void* __cdecl CreateFrameBufferResource(const wchar_t*, int);
class ShadowMaps { public:
 struct Partition { char pad[0x6a0]; FBRenderTargetResource* resource; int pad6a4; FrameBufferStage* stage; char pad6ac[0x18]; FBIAssignFloat32* horizontal; FBIAssignFloat32* vertical; int pad6cc; };
 struct PartitionDescription { float range; unsigned mapSize; int format; };
 static Partition* s_partitions; static unsigned s_partitionCount; static FrameBufferEffect* s_effect; static FBRenderTargetResource* s_temporaryTarget; static int s_mapSize,s_mapFormat; static PartitionDescription* s_partitionDescriptions;
 static void CreateBlurFilters();
};
}
// FUNCTION: 0x00454510
void Renderer::ShadowMaps::CreateBlurFilters() {
 static float s_initialBlurWidth = 1.0f;
 if (s_partitions && s_effect && !s_temporaryTarget) {
  s_temporaryTarget = (FBRenderTargetResource*)CreateFrameBufferResource(L"ISMTemporaryTarget",0);
  s_temporaryTarget->width = s_mapSize;
  s_temporaryTarget->height = s_mapSize;
  s_temporaryTarget->SetFormat(s_mapFormat);
  if (s_temporaryTarget->Create()) {
   s_effect->AddResource(s_temporaryTarget);
   for (unsigned i=0;i<s_partitionCount;++i) {

    s_partitions[i].stage = new FrameBufferStage(L"Filtering stage",11);
    FrameBufferFilter* h = new FrameBufferFilter(L"Horizontal filter",L"GaussianBlur");
    FrameBufferFilter* v = new FrameBufferFilter(L"Vertical filter",L"GaussianBlur");
    if (!h->enabled4 || !v->enabled4) { delete h; delete v; delete s_partitions[i].stage; s_partitions[i].stage=0; }
    else {
     s_partitions[i].horizontal = new FBIAssignFloat32(h,L"fBlurWidth",s_initialBlurWidth);
     s_partitions[i].vertical = new FBIAssignFloat32(v,L"fBlurWidth",s_initialBlurWidth);
     h->SetTextureParameter(L"Decal0",&s_partitions[i].resource->texture);
     h->AddInstruction(s_partitions[i].horizontal);
     h->AddInstruction(new FBIAssignFloat32(h,L"fWindowWidth",(float)s_partitionDescriptions[i].mapSize));
     h->AddInstruction(new FBIBindTarget(s_temporaryTarget,0,0));
     h->AddInstruction(new FBIRunSemantic(h,h->FindSemantic(L"HBlurShadow"),s_temporaryTarget));
     v->SetTextureParameter(L"Decal0",&s_temporaryTarget->texture);
     v->AddInstruction(s_partitions[i].vertical);
     v->AddInstruction(new FBIAssignFloat32(v,L"fWindowHeight",(float)s_partitionDescriptions[i].mapSize));
     v->AddInstruction(new FBIBindTarget(s_partitions[i].resource,0,0));
     v->AddInstruction(new FBIRunSemantic(v,v->FindSemantic(L"VBlurShadow"),s_partitions[i].resource));
     s_partitions[i].stage->AddFilter((unsigned)h); s_partitions[i].stage->AddFilter((unsigned)v); s_effect->AddStage((unsigned)s_partitions[i].stage);
    }
   }
  }
 }
}


