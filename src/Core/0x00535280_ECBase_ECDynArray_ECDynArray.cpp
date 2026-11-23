namespace Math {
struct Vector4f { float x, y, z, w; };
}

namespace std {
template<class T> class vector {
public:
    explicit vector(unsigned int count);
    ~vector();

private:
    int _Alval;
    T* first;
    T* last;
    T* _Myend;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    explicit ECDynArray(unsigned int count = 0) : std::vector<T>(count) {}
};
}

// SpeedTreeLibrary uses this default constructor callback for its Vector4f arrays.
// FUNCTION: 0x00535280 ECBase::ECDynArray<Math::Vector4f>::`default constructor closure'
void InstantiateVector4fArrayConstructor()
{
    ECBase::ECDynArray<Math::Vector4f> arrays[5];
}
