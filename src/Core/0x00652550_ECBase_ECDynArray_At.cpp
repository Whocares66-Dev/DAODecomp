namespace ECBase {
template<class T> class ECStaticArray {
public:
    static T s_default;
};

template<class T> class ECDynArray {
public:
    T* data;
    unsigned int count;
    T* At(unsigned int index);
};
}

// FUNCTION: 0x00652550
float* ECBase::ECDynArray<float>::At(unsigned int index)
{
    if (!(index < count)) {
        return &ECBase::ECStaticArray<float>::s_default;
    }
    return data + index;
}
