#pragma once

#include "Graphics/IMemoryFootprint.h"
#include "Math/AABB.h"

namespace GraphicsStructures {
template <class T>
class Array {
public:
    Array(unsigned int capacity = 0);
    ~Array();
    void SetSize(unsigned int count);
    T* data;
    unsigned int size;
    unsigned int capacity;
};

struct TriggerSubObject : public Graphics::IMemoryFootprint {
public:
    TriggerSubObject(const void* srcPoints, const void* srcCorners, unsigned int pointCount, unsigned int cornerCount);
    virtual ~TriggerSubObject() throw();
    virtual void GetMemoryFootprint(int* systemBytes, int* otherBytes);
    Array<Math::Vector4f> triangleCorners;
    Array<Math::Vector4f> points;
    Math::AABB collision;
};
}
