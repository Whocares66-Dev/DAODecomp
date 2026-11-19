class Core {
public:
    int pad0[1];
    int begin;
    int end;
    void FUN_004571A0(unsigned int n);
    template<class T> void VectorReserveIfLarger(unsigned int size);
};

// FUNCTION: 0x004572A0
template<class T> void Core::VectorReserveIfLarger(unsigned int size)
{
    int count;
    if (this->begin == 0) {
        count = 0;
    } else {
        count = (this->end - this->begin) >> 2;
    }
    if (size > count) {
        this->FUN_004571A0(size);
    }
}

template void Core::VectorReserveIfLarger<unsigned int>(unsigned int);
