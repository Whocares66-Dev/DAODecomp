namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* _Myend;
    void FUN_00A2E260(unsigned int size);
    void reserve(unsigned int size);
};
}
// FUNCTION: 0x00A2E3B0 std::vector<unsigned char>::reserve
template<class T> void std::vector<T>::reserve(unsigned int size)
{
    unsigned int room;
    if (this->first == 0) {
        room = 0;
    } else {
        room = (unsigned int)(this->last - this->first);
    }
    if (size > room) {
        this->FUN_00A2E260(size);
        return;
    }
}
template void std::vector<unsigned char>::reserve(unsigned int);
