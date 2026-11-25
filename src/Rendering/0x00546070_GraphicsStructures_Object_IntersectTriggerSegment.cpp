#include "GraphicsStructures/Object.h"
#include <xmmintrin.h>
#include "GraphicsStructures/TriggerSubObject.h"
#include "Math/AABB.h"
// Preserve the originally inlined bounds construction and base destruction.
__forceinline Math::CollisionObject::~CollisionObject() {}
namespace Geometry { bool ClipSegmentToAABB(void*,void*,void*,void*,float*,float*); }
// FUNCTION: 0x00546070
bool GraphicsStructures::Object::IntersectTriggerSegment(void* start, void* end, int* index, void* hit, void* tolerance) {

 struct V { void* volatile savedHit; void* volatile savedTolerance; float x,y,z,w; int extra[3]; int* volatile savedIndex; }; V tol; tol.savedIndex=index; tol.savedHit=hit; tol.savedTolerance=tolerance; Math::AABB box;
 
 tol.x=s_triggerSegmentTolerance; tol.y=s_triggerSegmentTolerance; tol.z=s_triggerSegmentTolerance;
 TriggerSubObject* t=triggerSubObject;
 *(__m128*)&box.min = _mm_sub_ps(*(__m128*)&t->collision.min,*(__m128*)&tol.x);
 tol.x=s_triggerSegmentTolerance; tol.y=s_triggerSegmentTolerance; tol.z=s_triggerSegmentTolerance;
 *(__m128*)&box.max = _mm_add_ps(*(__m128*)&t->collision.max,*(__m128*)&tol.x);
 if (!Geometry::ClipSegmentToAABB(start,end,&box.min,&box.max,0,0)) return false;
 unsigned char result = FindTriggerVertexNearSegment(start,end,tol.savedIndex,tol.savedHit); if (result == 1) return result;
 return IntersectTriggerPolygonSegment(start,end,tol.savedHit,1.0f,tol.savedTolerance)!=0;
}






