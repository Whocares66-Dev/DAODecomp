#include <xmmintrin.h>
#include "GraphicsStructures/TriggerSubObject.h"  // verified class header (tools/adopt.py)
#include "Math/AABB.h"  // verified class header (tools/adopt.py)
// Preserve the originally inlined bounds construction and base destruction.
__forceinline Math::CollisionObject::~CollisionObject() {}
__forceinline Math::AABB::AABB()
    : min(Vector4f::ZeroXYZ), max(Vector4f::ZeroXYZ), center(Vector4f::ZeroXYZ) {}
// Integer storage preserves the original function's stack-buffer classification.
struct SegmentBoundsStorage {
    int words[sizeof(Math::AABB) / sizeof(int)];
    SegmentBoundsStorage() { ((Math::AABB*)words)->Math::AABB::AABB(); }
    ~SegmentBoundsStorage() { ((Math::AABB*)words)->Math::AABB::~AABB(); }
};
namespace GraphicsStructures {
class Object { public: virtual ~Object(); bool IntersectTriggerSegment(void*,void*,int*,void*,void*); unsigned char FindTriggerVertexNearSegment(void*,void*,int*,void*); int IntersectTriggerPolygonSegment(void*,void*,void*,float,void*); static float s_triggerSegmentTolerance; char pad[0x244]; TriggerSubObject* triggerSubObject; };
}
namespace Geometry { bool ClipSegmentToAABB(void*,void*,void*,void*,float*,float*); }
// FUNCTION: 0x00546070
bool GraphicsStructures::Object::IntersectTriggerSegment(void* start, void* end, int* index, void* hit, void* tolerance) {

 struct V { void* volatile savedHit; void* volatile savedTolerance; float x,y,z,w; int extra[3]; int* volatile savedIndex; }; V tol; tol.savedIndex=index; tol.savedHit=hit; tol.savedTolerance=tolerance; SegmentBoundsStorage bounds; Math::AABB& box = *(Math::AABB*)bounds.words;
 
 tol.x=s_triggerSegmentTolerance; tol.y=s_triggerSegmentTolerance; tol.z=s_triggerSegmentTolerance;
 TriggerSubObject* t=triggerSubObject;
 *(__m128*)&box.min = _mm_sub_ps(*(__m128*)&t->collision.min,*(__m128*)&tol.x);
 tol.x=s_triggerSegmentTolerance; tol.y=s_triggerSegmentTolerance; tol.z=s_triggerSegmentTolerance;
 *(__m128*)&box.max = _mm_add_ps(*(__m128*)&t->collision.max,*(__m128*)&tol.x);
 if (!Geometry::ClipSegmentToAABB(start,end,&box.min,&box.max,0,0)) return false;
 unsigned char result = FindTriggerVertexNearSegment(start,end,tol.savedIndex,tol.savedHit); if (result == 1) return result;
 return IntersectTriggerPolygonSegment(start,end,tol.savedHit,1.0f,tol.savedTolerance)!=0;
}






