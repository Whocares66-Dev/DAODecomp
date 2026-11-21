// Candidate for 0x004F3720 ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(const ECBase::ECDynArray<Math::VectorUA4f>&).

#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {  }

namespace GraphicsStructures {
template <class T>
class Array {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    Array() : first(0), last(0), end(0) {}
    ~Array();
};
}

namespace ECBase {
template <class T>
class ECDynArray : public GraphicsStructures::Array<T> {
public:
    ECDynArray(const ECDynArray& source);
    void Assign(const ECDynArray& source);
};
}

// FUNCTION: 0x004F3720
template <>
ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(const ECBase::ECDynArray<Math::VectorUA4f>& source)
{
    this->Assign(source);
}
