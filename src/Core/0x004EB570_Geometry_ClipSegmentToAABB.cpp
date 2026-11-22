#include <xmmintrin.h>
struct Vec4f { float x,y,z,w; };
class Geometry { public:
 static unsigned char ComputeOutcode(const Vec4f*,const Vec4f*,const Vec4f*);
 static bool ClipSegmentToAABB(const Vec4f*,const Vec4f*,const Vec4f*,const Vec4f*,Vec4f*,Vec4f*);
};
unsigned char Geometry::ComputeOutcode(const Vec4f* point, const Vec4f* boxMax, const Vec4f* boxMin) {
 unsigned char r=0;
 if(point->x > boxMin->x) r=1; else if(point->x < boxMax->x) r=2;
 if(point->y > boxMin->y) r |= 4; else if(point->y < boxMax->y) r |= 8;
 if(point->z > boxMin->z) r |= 16; else if(point->z < boxMax->z) r |= 32;
 return r;
}
// FUNCTION: 0x004EB570
bool Geometry::ClipSegmentToAABB(const Vec4f* from,const Vec4f* to,const Vec4f* min,const Vec4f* max,Vec4f* hitOut,Vec4f* normalOut) {
 volatile bool result=false;
 unsigned char code=ComputeOutcode(from,min,max);
 if (!code) { if(hitOut) _mm_store_ps(&hitOut->x,_mm_load_ps(&from->x)); result=true; return result; }
 if (code & ComputeOutcode(to,min,max)) { result=false; return result; }
 __declspec(align(16)) Vec4f delta; _mm_store_ps(&delta.x,_mm_sub_ps(_mm_load_ps(&to->x),_mm_load_ps(&from->x)));
 struct { float z,x,y; } normal;
 normal.x=0; normal.y=0; normal.z=0;
 struct { float z,x,y; } point;
 if(code & 1) {
 point.z=(max->x-from->x)/delta.x; point.y=from->y*(1.0f-point.z)+to->y*point.z; point.z=from->z*(1.0f-point.z)+to->z*point.z;
 if(point.y>=min->y && point.y<=max->y && point.z>=min->z && point.z<=max->z) { point.x=max->x; normal.x=1; goto hit; }
 } else if(code & 2) {
 point.z=(min->x-from->x)/delta.x; point.y=from->y*(1.0f-point.z)+to->y*point.z; point.z=from->z*(1.0f-point.z)+to->z*point.z;
 if(point.y>=min->y && point.y<=max->y && point.z>=min->z && point.z<=max->z) { point.x=min->x; normal.x=-1; goto hit; }
 }
 if(code & 4) {
 point.z=(max->y-from->y)/delta.y; point.x=from->x*(1.0f-point.z)+to->x*point.z; point.z=from->z*(1.0f-point.z)+to->z*point.z;
 if(point.x>=min->x && point.x<=max->x && point.z>=min->z && point.z<=max->z) { point.y=max->y; normal.y=1; goto hit; }
 } else if(code & 8) {
 point.z=(min->y-from->y)/delta.y; point.x=from->x*(1.0f-point.z)+to->x*point.z; point.z=from->z*(1.0f-point.z)+to->z*point.z;
 if(point.x>=min->x && point.x<=max->x && point.z>=min->z && point.z<=max->z) { point.y=min->y; normal.y=-1; goto hit; }
 }
 if(code & 16) {
 normal.z=(max->z-from->z)/delta.z; point.x=from->x*(1.0f-normal.z)+to->x*normal.z; point.y=from->y*(1.0f-normal.z)+to->y*normal.z;
 if(point.x>=min->x && point.x<=max->x && point.y>=min->y && point.y<=max->y) { point.z=max->z; normal.z=1; goto hit; }
 } else if(code & 32) {
 normal.z=(min->z-from->z)/delta.z; point.x=from->x*(1.0f-normal.z)+to->x*normal.z; point.y=from->y*(1.0f-normal.z)+to->y*normal.z;
 if(point.x>=min->x && point.x<=max->x && point.y>=min->y && point.y<=max->y) { point.z=min->z; normal.z=-1; goto hit; }
 }
 return result;
 hit: result=true; if(hitOut) { hitOut->x=point.x; hitOut->y=point.y; hitOut->z=point.z; }
 if(normalOut) {normalOut->x=normal.x;normalOut->y=normal.y;normalOut->z=normal.z;} return result;
}


