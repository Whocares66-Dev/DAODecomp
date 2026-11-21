template<class T> struct GPoint { T x,y; };
struct GMatrix2D { float a,b,c,d,e,f; void SetIdentity(); void TransformByInverse(GPoint<float>*, const GPoint<float>&) const; };
struct Out0097DB20 { void* unk0; unsigned char unk4,unk5; float unk8,unkC,unk10,unk14,unk18,unk1C; };
struct This0097DB20 { char pad0[0x918]; float unk918,unk91C; void FUN_0097DB20(Out0097DB20*); };
struct AnonymousThis { void FUN_0097B040(GMatrix2D*); };
#pragma pack(push,4)
struct Value { unsigned char type; double number; void FUN_00983360(); };
#pragma pack(pop)
double FUN_00920130(double);
__forceinline float minf(float a,float b) { return a < b ? a : b; }
__forceinline float maxf(float a,float b) { return a < b ? b : a; }
struct Object0097DD20 {
 virtual void v0(); virtual void v4(); virtual void v8(); virtual void vC(); virtual void v10(); virtual void v14(); virtual void v18(int); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual This0097DB20* v40();
 virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C(); virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC(); virtual void vB0(); virtual void vB4(); virtual void vB8(); virtual void vBC(); virtual void vC0(); virtual void vC4(); virtual void vC8(); virtual void vCC(); virtual void vD0(); virtual void vD4(); virtual void vD8(); virtual void vDC(); virtual void vE0(); virtual void vE4(); virtual void vE8(); virtual void vEC(); virtual void vF0(int,Value*,int);
 char pad4[0x20]; AnonymousThis* unk24;
 void FUN_0097DD20();
};
#pragma float_control(precise,off,push)
// Updates position from the current pointer and optional bounds.
// FUNCTION: 0x0097DD20
void Object0097DD20::FUN_0097DD20() {
 Out0097DB20 data;
 data.unkC=0; data.unk8=0; data.unk14=0; data.unk10=0; data.unk1C=0; data.unk0=0; data.unk18=0; data.unk4=0; data.unk5=0;
 This0097DB20* p=v40(); p->FUN_0097DB20(&data);
 if (this==data.unk0) {
  GPoint<float> in; GPoint<float> out; union { GMatrix2D t; Value v; Value w; }; { in.x=p->unk918; in.y=p->unk91C;
  GMatrix2D m; m.SetIdentity();
  AnonymousThis* parent=unk24; if (parent) { t.SetIdentity(); parent->FUN_0097B040(&t); m.a=t.a; m.b=t.b; m.c=t.c; m.d=t.d; m.e=t.e; m.f=t.f; }
  m.TransformByInverse(&out,in); }
  
  if (data.unk5) { out.x=(volatile float&)data.unk18+out.x; out.y=(volatile float&)data.unk1C+out.y; out.x=maxf(minf(out.x,data.unk10),data.unk8); out.y=maxf(minf(out.y,data.unk14),data.unkC); } else { out.x=(volatile float&)data.unk18+out.x; out.y=(volatile float&)data.unk1C+out.y; }
  v18(0);
  { v.type=3; v.number=FUN_00920130(out.x); vF0(0,&v,0); if(v.type>=5) v.FUN_00983360(); }
  { w.type=3; w.number=FUN_00920130(out.y); vF0(1,&w,0); if(w.type>=5) w.FUN_00983360(); }
 }
}






#pragma float_control(pop)
