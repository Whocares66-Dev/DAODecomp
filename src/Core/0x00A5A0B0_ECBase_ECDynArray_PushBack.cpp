namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {
template<class T> class Array {
public:
    void SetCapacity(unsigned int n);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void PushBack(const T& value);
    T* unk0;
    unsigned int unk4;
    unsigned int unk8;
};
}

// FUNCTION: 0x00A5A0B0
void ECBase::ECDynArray<Math::Vector4f>::PushBack(const Math::Vector4f& value)
{
    if (unk4 == unk8) {
        double d;
        if (unk8 != 0) {
            d = (double)(float)unk8 * 1.4140000343322754;
        } else {
            d = 16.0;
        }
        unsigned int newCap = (unsigned int)d;
        ((GraphicsStructures::Array<Math::Vector4f>*)this)->SetCapacity(newCap);
    }
    Math::Vector4f* dst = (Math::Vector4f*)unk0 + unk4;
    unk4 = unk4 + 1;
    dst->x = value.x;
    dst->y = value.y;
    dst->z = value.z;
    dst->w = value.w;
}
