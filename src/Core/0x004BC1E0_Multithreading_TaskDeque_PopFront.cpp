namespace std {
template<class T> struct deque {
    int base0;
    int base4;
    T* front();
};
}

class TaskDeque : public std::deque<unsigned int> {
public:
    void* PopFront();
    static void* s_nullTask;
    int unk8;
    int unkC;
    int unk10;
};

// FUNCTION: 0x004BC1E0
void* TaskDeque::PopFront()
{
    if (unk10 == 0) {
        return s_nullTask;
    }
    unsigned int* p = front();
    if (unk10 != 0) {
        unkC = unkC + 1;
        if ((unsigned int)(unk8 * 4) <= (unsigned int)unkC) {
            unkC = 0;
        }
        int n = unk10 - 1;
        unk10 = n;
        if (n == 0) {
            unkC = 0;
        }
    }
    return (void*)*p;
}
