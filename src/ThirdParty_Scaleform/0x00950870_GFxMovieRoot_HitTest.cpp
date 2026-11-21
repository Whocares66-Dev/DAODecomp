template<class T> struct GPoint { T x,y; };
struct GMatrix2D { double data[3]; void SetIdentity(); void TransformByInverse(GPoint<float>*, const GPoint<float>&) const; };
struct GRect { float x1,y1,x2,y2; };
struct GFxCharacter {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual void GetBounds(GRect*, GMatrix2D*);
 virtual void v11(); virtual bool PointTest(GPoint<float>*, unsigned); virtual GFxCharacter* GetTopMostMouseEntity(GPoint<float>*, int, int);
 void FUN_0097B040(GMatrix2D*);
};
float FUN_00920110(float);
class GFxMovieRoot { public:
 char pad0[0x18]; struct Level { int unk0; GFxCharacter* entity; }; Level* list; unsigned count; char pad20[0x50]; float unk70,unk74,unk78,unk7C;
 bool HitTest(float x,float y,unsigned type);
};
// FUNCTION: 0x00950870
bool GFxMovieRoot::HitTest(float x,float y,unsigned type) {
 GPoint<float> p; p.x=unk70*x+unk78; p.y=unk74*y+unk7C;
 unsigned n=count;
 if(n > 0) {
 p.x=FUN_00920110(p.x); p.y=FUN_00920110(p.y);
 do {
 GFxCharacter* c=list[n-1].entity; GMatrix2D m; GRect bounds; GPoint<float> q; GPoint<float> point;
 m.SetIdentity(); c->GetBounds(&bounds,&m); point.x = p.x; point.y = p.y; m.SetIdentity(); c->FUN_0097B040(&m); m.TransformByInverse(&q,point);
 if(q.x<=bounds.x2 && q.x>=bounds.x1 && q.y<=bounds.y2 && q.y>=bounds.y1) {
 switch(type) { case 0: if(c->PointTest(&q,0)) return true; break; case 1: if(c->PointTest(&q,1)) return true; break; case 2: if(c->GetTopMostMouseEntity(&q,0,0)) return true; break; case 3: if(c->PointTest(&q,3)) return true; break; }
 }
 } while(--n);
 }
 return false;
}






