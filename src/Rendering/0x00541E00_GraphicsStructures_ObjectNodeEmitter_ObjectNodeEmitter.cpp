#include <xmmintrin.h>
#include <new>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace std { template<class T> class vector { public: vector(unsigned int); ~vector(); char p[16]; }; class wstring { public: wstring(); ~wstring(); char p[28]; }; }
namespace Stub { class Folded { public: void ClearDword_0x0(); int value; __forceinline Folded() { ClearDword_0x0(); } }; }
namespace Graphics { class IRenderableNode { public: virtual ~IRenderableNode(); Stub::Folded a; int b; int stamp; std::vector<unsigned int> items; void* umbraBlock; unsigned flags; int end; int pad; __forceinline IRenderableNode():stamp(-1),items(0),umbraBlock(0),flags(0x20000),end(-1) {} }; }
namespace Math { class AABB { public: virtual ~AABB(); char pad[0x10c]; float x,y,z,w; float a,b,c,d,e,f,g,h; __forceinline AABB():x(0),y(0),z(0),a(0),b(0),c(0),e(0),f(0),g(0) {} }; class __declspec(align(16)) Sphere { public: Sphere(); ~Sphere(); int pad[0xc]; }; }
namespace ECBase { template<class T> class ECDynArray { public: ECDynArray(unsigned); ~ECDynArray(); int pad[4]; }; }
namespace Multithreading { class Task { public: Task(int); virtual ~Task(); char pad[0x14]; }; }
namespace Graphics { class IAnimatableNode { public: virtual ~IAnimatableNode(); };  } namespace Physics { class ISimulatableNode { public: virtual ~ISimulatableNode(); }; } namespace FacialAnimation { class IFaceAnimatableNode { public: virtual ~IFaceAnimatableNode(); }; }
class Vector3 { public: float x,y,z; __forceinline Vector3(float a,float b,float c):x(a),y(b),z(c) {} }; class __declspec(align(16)) Vector3f { public: float x,y,z; __forceinline Vector3f(const Vector3& v):x(v.x),y(v.y),z(v.z) {} };
namespace GraphicsStructures {
class Object; class ObjectNodeBlueprint; class ObjectNodeEmitter;
class ObjectNode: public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint { public: ObjectNode(Object*,ObjectNodeBlueprint*); virtual ~ObjectNode(); char pad[0x170]; };
class EmitterParameters { public: EmitterParameters(); char pad[0xe0]; };
class EmitterUpdateTask: public Multithreading::Task { public: ObjectNodeEmitter* owner; EmitterUpdateTask(ObjectNodeEmitter* p):Task(1),owner(p) {} virtual ~EmitterUpdateTask(); };
} namespace Math { struct Vector4f { float x,y,z,w; Vector4f():x(0),y(0),z(0) {} Vector4f(float a):x(a),y(a),z(a) {} __forceinline Vector4f& operator=(const Vector3& v) { Vector3f tmp(v); *(__m128*)this=*(__m128*)&tmp; return *this; } }; } namespace GraphicsStructures {
struct Quaternion { float x,y,z,w; Quaternion():x(0),y(0),z(0),w(1) {} };
class ObjectNodeEmitter: public ObjectNode, public Graphics::IRenderableNode { public:
 Math::AABB aabb; Math::Vector4f v2f0,v300; int unk310; std::wstring text; EmitterParameters params; bool b410; int unk414; void* unk418; Math::Sphere sphere; Math::Vector4f v450,v460,v470,v480; Quaternion q490,q4a0,q4b0; bool b4c0; ECBase::ECDynArray<int> shapes; float f4d4; void* splatObject; bool b4dc; float opacity; void* manager; EmitterUpdateTask* task; bool b4ec; int index; float fade, direction; static float s_infinity;
 ObjectNodeEmitter(Object*,ObjectNodeBlueprint*); virtual ~ObjectNodeEmitter(); };
}
// FUNCTION: 0x00541E00
GraphicsStructures::ObjectNodeEmitter::ObjectNodeEmitter(Object* owner,ObjectNodeBlueprint* blueprint): ObjectNode(owner,blueprint), unk310(0), b410(false),unk414(0),unk418(0),b4c0(false),shapes(0),f4d4(0),splatObject(0),b4dc(false),opacity(1),manager(0),index(0),fade(1),direction(0) {
 Math::Vector4f* __restrict lower=&v2f0; Math::Vector4f* upper=&v300; *lower=Vector3(-s_infinity,-s_infinity,-s_infinity); *upper=Vector3(s_infinity,s_infinity,s_infinity); b4ec=false; task=new EmitterUpdateTask(this);
}

















