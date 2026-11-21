#include <xmmintrin.h>
namespace Math {
struct Vector4f { float x,y,z,w; Vector4f() : x(0),y(0),z(0) {} };
class AABB { public: virtual ~AABB() {} int pad[0x10c/4]; Vector4f center, min, max;  };
}
namespace GraphicsStructures {
class TriggerSubObject { public: char pad[0x130]; Math::Vector4f min,max; };
class Object { public: virtual ~Object(); bool IntersectTriggerSegment(void*,void*,int*,void*,void*); unsigned char FindTriggerVertexNearSegment(void*,void*,int*,void*); int IntersectTriggerPolygonSegment(void*,void*,void*,float,void*); static float s_triggerSegmentTolerance; char pad[0x244]; TriggerSubObject* triggerSubObject; };
}
namespace Geometry { bool ClipSegmentToAABB(void*,void*,void*,void*,float*,float*); }
// FUNCTION: 0x00546070
bool GraphicsStructures::Object::IntersectTriggerSegment(void* start, void* end, int* index, void* hit, void* tolerance) {

 struct V { void* volatile savedHit; void* volatile savedTolerance; float x,y,z,w; int extra[3]; int* volatile savedIndex; }; V tol; tol.savedIndex=index; tol.savedHit=hit; tol.savedTolerance=tolerance; Math::AABB box;
 
 tol.x=s_triggerSegmentTolerance; tol.y=s_triggerSegmentTolerance; tol.z=s_triggerSegmentTolerance;
 TriggerSubObject* t=triggerSubObject;
 *(__m128*)&box.center = _mm_sub_ps(*(__m128*)&t->min,*(__m128*)&tol.x);
 tol.x=s_triggerSegmentTolerance; tol.y=s_triggerSegmentTolerance; tol.z=s_triggerSegmentTolerance;
 *(__m128*)&box.min = _mm_add_ps(*(__m128*)&t->max,*(__m128*)&tol.x);
 if (!Geometry::ClipSegmentToAABB(start,end,&box.center,&box.min,0,0)) return false;
 unsigned char result = FindTriggerVertexNearSegment(start,end,tol.savedIndex,tol.savedHit); if (result == 1) return result;
 return IntersectTriggerPolygonSegment(start,end,tol.savedHit,1.0f,tol.savedTolerance)!=0;
}






