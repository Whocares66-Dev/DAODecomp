namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* operator=(const std::vector<T>& other);
    static void Reset(void* vec, ECDynArray<T>* self);
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x004ACB30
void ECBase::ECDynArray<unsigned int>::Reset(void* vec, ECBase::ECDynArray<unsigned int>* self)
{
    self->operator=(std::vector<unsigned int>(0));
}
