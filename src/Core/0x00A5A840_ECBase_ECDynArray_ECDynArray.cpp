namespace Math {
struct Vector4f {
    int pad[4];
};
}

namespace GraphicsStructures {
template<class T> struct Array {
    void* operator=(void* other);
};
}

namespace ECBase {
template<class T> class ECDynArray : public GraphicsStructures::Array<T> {
public:
    void* ECDynArray_init(void* other);
};
}

// FUNCTION: 0x00A5A840
void* ECBase::ECDynArray<Math::Vector4f>::ECDynArray_init(void* other)
{
    *(int*)this = 0;
    ((GraphicsStructures::Array<Math::Vector4f>*)this)->operator=(other);
    return this;
}
