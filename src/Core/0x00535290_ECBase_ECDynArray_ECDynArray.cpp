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

// SpeedTreeLibrary passes this compiler-generated callback to __ehvec_ctor
// for each of its two five-element arrays of ECDynArray<float>.
// FUNCTION: 0x00535290 ECBase::ECDynArray<float>::`default constructor closure'
void InstantiateFloatArrayConstructor()
{
    ECBase::ECDynArray<float> arrays[5];
}
