namespace ECBase {
template<class T> class ECDynArray {
public:
    void FUN_00500520(void* other);
    void* operator=(void* other);
};
}

// FUNCTION: 0x00500A30
void* ECBase::ECDynArray<unsigned char>::operator=(void* other)
{
    FUN_00500520(other);
    return this;
}
