struct GRect { float x1,y1,x2,y2; };
struct GRectF { float x1,y1,x2,y2; };
class GMatrix2D { public: float a,b,c,d,e,f; void SetIdentity(); GMatrix2D& Append(const GMatrix2D&); };
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GFxScale9GridInfo { public: int unk0,unk4,unk8; int pad[90]; GFxScale9GridInfo(const GRect&,const GMatrix2D&,const GMatrix2D&,float,const GRectF&) throw(); };
inline void* operator new(unsigned, void* p) throw() { return p; }
class GFxCharacter { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(GRectF*, GMatrix2D*); virtual void vf30(); virtual void vf34(); virtual GRect* vf38();
 char pad04[0x20]; GFxCharacter* unk24; char pad28[0x20]; GMatrix2D unk48;
 GFxScale9GridInfo* GetScale9GridInfo(float);
};
// FUNCTION: 0x0097B7A0
GFxScale9GridInfo* GFxCharacter::GetScale9GridInfo(float f) {
 GMatrix2D m; m.a=unk48.a; m.b=unk48.b; m.c=unk48.c; m.d=unk48.d; m.e=unk48.e; m.f=unk48.f;
 GFxCharacter* p=unk24;
 while (p) { if (p->vf38()) break; m.Append(p->unk48); p=p->unk24; }
 if (!p) return 0;
 GMatrix2D identity; identity.SetIdentity(); GRectF bounds; p->vf2C(&bounds,&identity);
 GFxScale9GridInfo* info=(GFxScale9GridInfo*)GMemory::Alloc(0x174);
 if (info) {
 info->unk4=0x56471e89; info->unk8=0x9fe1234a;
 return new (info) GFxScale9GridInfo(*p->vf38(),p->unk48,m,f,bounds); } else return 0;
}


