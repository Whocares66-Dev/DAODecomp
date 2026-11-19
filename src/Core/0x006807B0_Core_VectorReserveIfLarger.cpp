class Core {
public:
    int pad0[1];
    int begin;
    int end;
    void FUN_00680150(unsigned int size);
    template<class T> void VectorReserveIfLarger(unsigned int size);
};

// FUNCTION: 0x006807B0
template<class T> void Core::VectorReserveIfLarger(unsigned int size)
{
    unsigned int room;
    if (this->begin == 0) {
        room = 0;
    } else {
        room = this->end - this->begin;
    }
    if (size > room) {
        this->FUN_00680150(size);
        return;
    }
}

template void Core::VectorReserveIfLarger<unsigned char>(unsigned int);
