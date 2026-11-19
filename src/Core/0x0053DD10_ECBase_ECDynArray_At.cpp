namespace ECBase {
struct Element80 {
    int pad[0x14];
};

template<class T> class ECDynArray {
public:
    T* first;
    void* At(unsigned int index);
};
}

// FUNCTION: 0x0053DD10
void* ECBase::ECDynArray<ECBase::Element80>::At(unsigned int index)
{
    return first + index;
}
