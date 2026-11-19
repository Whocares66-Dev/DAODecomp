#include <xmmintrin.h>

struct Transform {
	float m[4][4];
};

class Transformable {
public:
	virtual void vf00();
	virtual void vf04();
	virtual Transform* GetTransform();
};

namespace Renderer {
class TransformDistanceLess {
public:
	float x;
	float y;
	float z;
	bool operator()(Transformable* a, Transformable* b);
};
}

using namespace Renderer;

__declspec(align(16)) struct Vec4 {
	float x, y, z, w;
	Vec4() {}
	Vec4(float a, float b, float c) { x = a; y = b; z = c; }
};

__forceinline Vec4 TranslationOf(Transform* t)
{
	Vec4 r;
	r.x = t->m[0][3];
	r.y = t->m[1][3];
	r.z = t->m[2][3];
	return r;
}

// FUNCTION: 0x0045B3B0
bool TransformDistanceLess::operator()(Transformable* a, Transformable* b)
{
	Vec4 self(x, y, z);
	Vec4 pa3 = TranslationOf(a->GetTransform());
	Vec4 pa;
	pa.x = pa3.x;
	pa.y = pa3.y;
	pa.z = pa3.z;
	Vec4 pb3 = TranslationOf(b->GetTransform());
	Vec4 pb;
	pb.x = pb3.x;
	pb.y = pb3.y;
	pb.z = pb3.z;
	__m128 da = _mm_sub_ps(*(__m128*)&pa, *(__m128*)&self);
	__m128 db = _mm_sub_ps(*(__m128*)&pb, *(__m128*)&self);
	Vec4 va;
	Vec4 vb;
	*(__m128*)&va = da;
	*(__m128*)&vb = db;
	float la = va.x * va.x + va.y * va.y + va.z * va.z;
	float lb = vb.x * vb.x + vb.y * vb.y + vb.z * vb.z;
	return la < lb;
}
