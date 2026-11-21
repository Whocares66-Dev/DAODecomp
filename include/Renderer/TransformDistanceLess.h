#pragma once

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
    bool operator()(Transformable* a, Transformable* b);
    float x;
    float y;
    float z;
};
}
