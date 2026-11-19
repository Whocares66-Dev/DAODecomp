#include <xmmintrin.h>

namespace Renderer {

__declspec(align(16)) struct Vec4 {
	float x, y, z, w;
};

class Node {
public:
	virtual void vf00();
	virtual void vf04();
	virtual void vf08();
	virtual void vf0C();
	virtual void vf10();
	virtual void vf14();
	virtual void vf18();
	virtual void vf1C();
	virtual void vf20();
	virtual void vf24();
	virtual void vf28();
	virtual void vf2C();
	virtual void vf30();
	virtual void vf34();
	virtual void vf38();
	virtual void vf3C();
	virtual void vf40();
	virtual void vf44();
	virtual void vf48();
	virtual void vf4C();
	virtual void vf50();
	virtual void vf54();
	virtual void vf58();
	virtual void vf5C();
	virtual void vf60();
	virtual void vf64();
	virtual void vf68();
	virtual void vf6C();
	virtual void vf70();
	virtual void unk74(Vec4* out);
};

class NodePositionDistanceLess {
public:
	float x;
	float y;
	float z;
	bool operator()(Node* a, Node* b);
};

// FUNCTION: 0x0045B0F0
bool NodePositionDistanceLess::operator()(Node* a, Node* b)
{
	Vec4 pb;
	Vec4 ref;
	Vec4 pa;
	ref.x = x;
	ref.y = y;
	ref.z = z;
	pa.x = 0.0f;
	pa.y = 0.0f;
	pa.z = 0.0f;
	pb.x = 0.0f;
	pb.y = 0.0f;
	pb.z = 0.0f;
	a->unk74(&pa);
	b->unk74(&pb);
	__m128 r = *(__m128*)&ref;
	*(__m128*)&ref = _mm_sub_ps(*(__m128*)&pa, r);
	*(__m128*)&pb = _mm_sub_ps(*(__m128*)&pb, r);
	float dA = (ref.y * ref.y + ref.x * ref.x) + ref.z * ref.z;
	float dB = (pb.y * pb.y + pb.x * pb.x) + pb.z * pb.z;
	return dA > dB;
}

}
