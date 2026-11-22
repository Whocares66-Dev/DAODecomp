#include <xmmintrin.h>
class MovementPathParams { public: int pad0; float radius; };
class MovementPath { public: int pad0[4]; MovementPathParams* parameters; };
struct __declspec(align(16)) Vec4f { float x,y,z,w; };
class World { public:
 class __declspec(align(16)) HitResult { public: int pad0[9]; HitResult(); };
 bool OverlapSphereNearest(HitResult*, Vec4f*, float, unsigned);
};
class CClientExoApp { public: int pad0[0x10c/4]; World* world; };
extern CClientExoApp* g_clientExoApp;
extern const double DAT_00B1B7D0;
class CCArea { public:
 float GetGridCellSize();
 float GetGridHeightAt(void*);
 float GetGroundHeight(const float*);
 int IsLocationSafe(Vec4f*, MovementPath*, int);
 bool IsSegmentClearExceptMover(void*,void*,void*,bool);
 float GroundHeight(void*,void*,void*);
 int GetSafeLocation(float*,float,MovementPath*,int,Vec4f*,bool,int,float);
};
// FUNCTION: 0x0073E370
int CCArea::GetSafeLocation(float* position,float maxRadius,MovementPath* path,int reachable,Vec4f* out,bool snap,int creatureCheck,float minRadius) {
 Vec4f p;
 float cell,ring;
 if (!path || !out) return 0;
 p.x=position[0]; p.y=position[1]; p.z=position[2];
 if(snap) p.z=GetGroundHeight(&p.x);
 if(minRadius==0.0f && IsLocationSafe(&p,path,creatureCheck)) { *(__m128*)out=*(__m128*)&p; return 1; }
 if(reachable) {
  World* world=g_clientExoApp->world;
  if(world) {
   float rr=path->parameters->radius > DAT_00B1B7D0 ? 0.15f : path->parameters->radius;
   World::HitResult hit;
   Vec4f offs;
   offs.x=0.0f; offs.y=0.0f; offs.z=(float)(rr+0.5+9.999999974752427e-07);
   Vec4f c;
   *(__m128*)&c=_mm_add_ps(*(__m128*)&offs,*(__m128*)&p);
   if(world->OverlapSphereNearest(&hit,&c,rr,0x2011124)) { *(__m128*)out=*(__m128*)&p; return 0; }
  }
 }
 cell=(float)(GetGridCellSize()*0.5);
 if(cell<=0.0f) { *(__m128*)out=*(__m128*)&p; return 0; }
 ring=minRadius<=0.0f ? cell : minRadius;
 double radiusLimit=maxRadius;
 while(ring<=radiusLimit) {
   float x0=position[0]-ring;
   float x1=position[0]+ring;
   float y0=position[1]-ring;
   float y1=ring+position[1];
   float x=x0;
   double limit=x1;
   if(x<=limit) {
    do {
     p.x=x; p.y=y0; p.z=GetGridHeightAt(&p);
     if(IsLocationSafe(&p,path,creatureCheck) && (!reachable || IsSegmentClearExceptMover(position,&p,path,true))) { p.z=GroundHeight(&p,0,0); *(__m128*)out=*(__m128*)&p; return 1; }
     p.x=x; p.y=y1; p.z=GetGridHeightAt(&p);
     if(IsLocationSafe(&p,path,creatureCheck) && (!reachable || IsSegmentClearExceptMover(position,&p,path,true))) {
      p.z=GroundHeight(&p,0,0); *(__m128*)out=*(__m128*)&p; return 1;
     }
     x=cell+x;
    } while(x<=limit);
   }
   float y=y0+cell;
   limit=y1-cell;
   if(y<=limit) {
    do {
     p.x=x0; p.y=y; p.z=GetGridHeightAt(&p);
     if(IsLocationSafe(&p,path,creatureCheck) && (!reachable || IsSegmentClearExceptMover(position,&p,path,true))) {
      p.z=GroundHeight(&p,0,0); *(__m128*)out=*(__m128*)&p; return 1;
     }
     p.x=x1; p.y=y; p.z=GetGridHeightAt(&p);
     if(IsLocationSafe(&p,path,creatureCheck) && (!reachable || IsSegmentClearExceptMover(position,&p,path,true))) { p.z=GroundHeight(&p,0,0); *(__m128*)out=*(__m128*)&p; return 1; }
     y=cell+y;
    } while(y<=limit);
   }
   ring=ring+cell;

 }
 return 0;

}
