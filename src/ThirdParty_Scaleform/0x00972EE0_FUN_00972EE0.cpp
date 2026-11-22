struct Point { float x,y; };
struct Mesh { char pad[0x14]; Point** points; };
struct Contour { Mesh* mesh; unsigned count; unsigned start; char pad[12]; };
struct Data { char pad[0x1c]; unsigned count; char pad20[8]; Contour** contours; };
__forceinline void step(Point* p, float& minx, float& miny, float& maxx, float& maxy, Point& prev, float& area) {
 if (p->x < minx) minx=p->x;
 if (p->y < miny) miny=p->y;
 if (maxx < p->x) maxx=p->x;
 if (maxy < p->y) maxy=p->y;
 area += p->y * prev.x - p->x * prev.y;
 prev=*p;
}
// Finds the orientation of the contour extending the bounds.
// FUNCTION: 0x00972EE0
bool __stdcall FUN_00972EE0(Data* data) {
 float minx=1e10f, miny=1e10f, maxx=-1e10f, maxy=-1e10f;
 float bx=1e10f, by=1e10f, ex=-1e10f, ey=-1e10f;
 bool result=true;
 for (unsigned i=0; i<data->count; ++i) {
  Contour* c=&data->contours[i>>6][i&63];
  unsigned n=c->count;
  if (n>2) {
   unsigned start=c->start;
   
   unsigned last=start+n-1;
   Point prev=c->mesh->points[last>>8][last&255];
   float area=0;
   for (unsigned j=0; j<n; ++j) {
    unsigned k=c->start+j;
    step(&c->mesh->points[k>>8][k&255],minx,miny,maxx,maxy,prev,area);
   }
   if (minx<bx || miny<by || maxx>ex || maxy>ey) {
    bx=minx; by=miny; ex=maxx; ey=maxy; result=area>0;
   }
  }
 }
 return result;
}

