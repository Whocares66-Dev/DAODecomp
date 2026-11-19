// Candidate for 0x00573200 ECBase::ECDynArray<Math::Vector4f>::ECDynArray(const ECBase::ECDynArray<Math::Vector4f>&). Check: python tools/daocheck.py <this file>

namespace Math { struct Vector4f { float v[4]; }; }

namespace GraphicsStructures {
template <class T>
class Array {
public:
    int unk0;
    void* operator=(void* src);
};
}

namespace ECBase {
template <class T>
class ECDynArray : public GraphicsStructures::Array<T> {
public:
    ECDynArray(const ECDynArray& source);
};
}

// FUNCTION: 0x00573200
template <>
ECBase::ECDynArray<Math::Vector4f>::ECDynArray(const ECBase::ECDynArray<Math::Vector4f>& source)
{
    this->unk0 = 0;
    GraphicsStructures::Array<Math::Vector4f>::operator=(const_cast<ECDynArray*>(&source));
}
