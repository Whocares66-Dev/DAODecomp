namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int GetSize();
    int pad0;
    int begin;
    int end;
};
}

// FUNCTION: 0x00546870
unsigned int ECBase::ECDynArray<unsigned char>::GetSize()
{
    if (begin == 0) {
        return 0;
    }
    return (end - begin) / 20;
}
