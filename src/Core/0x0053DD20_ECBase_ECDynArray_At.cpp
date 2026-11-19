namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    void* At(unsigned int index);
};
}

namespace Math {
struct Elem12 { int pad[3]; };
}

// FUNCTION: 0x0053DD20
void* ECBase::ECDynArray<Math::Elem12>::At(unsigned int index)
{
    return first + index;
}
