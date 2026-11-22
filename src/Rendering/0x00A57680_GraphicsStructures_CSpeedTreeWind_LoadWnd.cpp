#include "Resources.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
class Resource; 
#include <xmmintrin.h>
namespace Gff4 {

struct StructReader { int p[4]; TemplateView* GetTemplateView(void*); __forceinline float ReadFloatId(unsigned id, float* value, void* view) { void* field=GetTemplateView(view)->FindFieldById(id); return ReadFloat(field,value); } float ReadFloat(void*,float*); unsigned char ReadByte(void*,unsigned char*); __forceinline unsigned char ReadByteId(unsigned id,unsigned char* value,void* view) { void* field=GetTemplateView(view)->FindFieldById(id); return ReadByte(field,value); } void* ReadFloatVector3(void*,const void*,const float*); void* ReadFloatVector4(void*,void*,float*); };
struct ImageView { void* data; unsigned size; void* GetRootStructReader(void*); __forceinline bool IsValid() { return data && size>0x1c && ((unsigned*)data)[0]==0x20464647 && ((unsigned*)data)[1]==0x302e3456; } };
}
struct __declspec(align(16)) Vector3 { float x,y,z,w; __forceinline Vector3& operator=(const Vector3& src) { *(__m128*)this=*(__m128*)&src; return *this; } static Vector3* Normalized(Vector3*, const Vector3*); };
namespace GraphicsStructures { class CSpeedTreeWind { public:
 char pad0[0x10]; float unk10,unk14,gustDurationMin,gustDurationMax,gustFrequency; char pad24[0x6c]; float cloth[10]; char padb8[8]; Vector3 clothDirection;
 bool LoadWnd(void*);
 void SetStrengthAndDirection(float,void*,bool); void SetGustDurationMinMax(float,float); void SetResponseAndLimit(float,float); void SetMaxBendAngle(float); void SetNumWindMatricesAndLeafAngles(int,int); void SetBranchOscillationX(float,float,float,float); void SetBranchOscillationY(float,float,float,float); void SetLeafRocking(float,float,float,float); void SetLeafRustling(float,float,float,float);
 void SetFloatPair_0x10(float,float); void SetFloat_0x20(float); void SetFloat2_0x24(float,float);
}; }
extern unsigned DAT_00AF046C;
void GraphicsStructures::CSpeedTreeWind::SetFloatPair_0x10(float a,float b) { unk10=a; unk14=b; }
void GraphicsStructures::CSpeedTreeWind::SetGustDurationMinMax(float a,float b) { gustDurationMin=a; gustDurationMax=b; }
void GraphicsStructures::CSpeedTreeWind::SetFloat_0x20(float f) { gustFrequency=f; }
// FUNCTION: 0x00A57680
bool GraphicsStructures::CSpeedTreeWind::LoadWnd(void* name) {
 static float s_defaultGustFrequency=9.96f;
 Resources resource = Resources::Find(name,DAT_00AF046C);
 if (!resource.resource) return false; {
 struct { struct { float def,b,a,d,c; } settings; Gff4::ImageView image; Gff4::StructReader reader; } input;
 Gff4::ImageView& image=input.image; unsigned size=resource.Size(); image.data=resource.Data(); image.size=size;
 if (!image.IsValid()) return false; {
 Gff4::StructReader& reader=input.reader; image.GetRootStructReader(&reader);
 struct { Vector3 v; Vector3 d; int view[4]; } vectors;
 Vector3& v=vectors.v; Vector3& d=vectors.d; Vector3& temp=*(Vector3*)vectors.view; int* view=vectors.view;

 input.settings.def=0.0f; input.settings.def=reader.ReadFloatId(0x55f3,&input.settings.def,&d);
 d.x=0.0f; d.y=0.0f; d.z=0.0f;
 reader.ReadFloatVector3(&v,reader.GetTemplateView(view)->FindFieldById(0x55f4),&d.x);
 *(__m128*)&v=*(__m128*)Vector3::Normalized(&temp,&v); SetStrengthAndDirection(input.settings.def,&v,true);
 input.settings.def=0.0f; input.settings.a=reader.ReadFloatId(0x55fa,&input.settings.def,view);
 input.settings.def=0.0f; input.settings.b=reader.ReadFloatId(0x55fb,&input.settings.def,view);
 input.settings.def=0.0f; input.settings.c=reader.ReadFloatId(0x55fc,&input.settings.def,view);
 input.settings.def=0.0f; input.settings.d=reader.ReadFloatId(0x55fd,&input.settings.def,view);
 input.settings.def=s_defaultGustFrequency; input.settings.def=reader.ReadFloatId(0xe92,&input.settings.def,view)/60.0;
 SetFloatPair_0x10(input.settings.a,input.settings.b); SetGustDurationMinMax(input.settings.c,input.settings.d); SetFloat_0x20(input.settings.def);
 unsigned char byte=0; char m=reader.ReadByteId(0x5604,&byte,view);
 byte=0; char n=reader.ReadByteId(0x5605,&byte,view); SetNumWindMatricesAndLeafAngles(m,n);
 input.settings.c=0.0f; input.settings.d=reader.ReadFloatId(0x5606,&input.settings.c,view);
 input.settings.c=0.0f; input.settings.c=reader.ReadFloatId(0x5607,&input.settings.c,view); SetResponseAndLimit(input.settings.d,input.settings.c);
 input.settings.c=0.0f; input.settings.c=reader.ReadFloatId(0x5608,&input.settings.c,view); SetMaxBendAngle(input.settings.c);
 input.settings.c=0.0f; input.settings.d=reader.ReadFloatId(0x5609,&input.settings.c,view);
 input.settings.c=0.0f; input.settings.c=reader.ReadFloatId(0x560a,&input.settings.c,view); SetFloat2_0x24(input.settings.d,input.settings.c);
 v.x=0.0f; v.y=0.0f; v.z=0.0f; v.w=1.0f; reader.ReadFloatVector4(&d,reader.GetTemplateView(view)->FindFieldById(0x560b),&v.x); SetBranchOscillationX(d.x,d.z,d.y,d.w);
 d.x=0.0f; d.y=0.0f; d.z=0.0f; d.w=1.0f; reader.ReadFloatVector4(&v,reader.GetTemplateView(view)->FindFieldById(0x560c),&d.x); SetBranchOscillationY(v.x,v.z,v.y,v.w);
 d.x=0.0f; d.y=0.0f; d.z=0.0f; d.w=1.0f; reader.ReadFloatVector4(&v,reader.GetTemplateView(view)->FindFieldById(0x560d),&d.x); SetLeafRocking(v.x,v.z,v.y,v.w);
 d.x=0.0f; d.y=0.0f; d.z=0.0f; d.w=1.0f; reader.ReadFloatVector4(&v,reader.GetTemplateView(view)->FindFieldById(0x560e),&d.x); SetLeafRustling(v.x,v.z,v.y,v.w);
 input.settings.c=0.0f; input.settings.d=0.0f; input.settings.c=reader.ReadFloatId(0x5610,&input.settings.c,view); cloth[0]=reader.ReadFloatId(0x560f,&input.settings.d,&d); cloth[1]=input.settings.c;
 input.settings.c=0.0f; (volatile float&)input.settings.c=reader.ReadFloatId(0x5611,&input.settings.c,view); cloth[2]=(volatile float&)input.settings.c;
 input.settings.c=0.0f; input.settings.d=0.0f; input.settings.a=reader.ReadFloatId(0x5613,&input.settings.c,view); input.settings.c=reader.ReadFloatId(0x5612,&input.settings.d,&d); cloth[3]=input.settings.c; cloth[4]=input.settings.a;
 input.settings.c=0.0f; input.settings.d=0.0f; input.settings.a=reader.ReadFloatId(0x5615,&input.settings.c,view); input.settings.c=reader.ReadFloatId(0x5614,&input.settings.d,&d); cloth[5]=input.settings.c; cloth[6]=input.settings.a;
 input.settings.c=0.0f; input.settings.d=0.0f; input.settings.a=reader.ReadFloatId(0x5617,&input.settings.c,view); input.settings.c=reader.ReadFloatId(0x5616,&input.settings.d,&d); cloth[7]=input.settings.c; cloth[8]=input.settings.a;
 input.settings.c=0.0f; d.x=0.0f; d.y=0.0f; d.z=0.0f; reader.ReadFloatVector3(&v,reader.GetTemplateView(view)->FindFieldById(0x5619),&d.x);
 input.settings.c=reader.ReadFloatId(0x5618,&input.settings.c,&d); cloth[9]=input.settings.c; clothDirection=v; return true;
 }
 }
 return false;
}
