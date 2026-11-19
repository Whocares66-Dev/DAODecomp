void __cdecl _invalid_parameter_noinfo();
void operator delete(void* p);
extern unsigned int DAT_00C348B4;

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    void _Tidy();
    int size() { return first == 0 ? 0 : ((int)last - (int)first) >> 2; }
    bool empty() { return first == 0 || size() == 0; }
    T& front() {
        if (first == 0 || size() == 0) return DAT_00C348B4;
        if (!(0u < (unsigned int)size())) _invalid_parameter_noinfo();
        return first[0];
    }
};
}

class HostilityRow {
public:
    bool RemoveHostileGroup(unsigned int group);
    int unk0;
    std::vector<unsigned int>* groups;
    void Clear();
};

// FUNCTION: 0x0064BB80
void HostilityRow::Clear()
{
    if (groups != 0) {
        while (!groups->empty()) {
            RemoveHostileGroup(groups->front());
        }
        std::vector<unsigned int>* v = groups;
        if (v != 0) {
            v->_Tidy();
            operator delete(v);
        }
        groups = 0;
    }
}
