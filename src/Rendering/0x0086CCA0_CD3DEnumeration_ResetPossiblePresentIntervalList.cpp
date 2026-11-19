namespace std {
template<class T> struct vector {
    T* first; T* last; T* end;
    void _Tidy(bool built) throw();
    void push_back(const T& v);
    ~vector() { _Tidy(false); }
};
}

class CD3DEnumeration {
public:
    int pad0[2];
    std::vector<void*> list8;
    int pad1[1];
    std::vector<void*> list18;
    int pad2[1];
    std::vector<void*> list28;
    void ResetPossiblePresentIntervalList();
};

// FUNCTION: 0x0086CCA0
void CD3DEnumeration::ResetPossiblePresentIntervalList()
{
    list28._Tidy(false);
    void* v;
    v = (void*)0x80000000;
    list28.push_back(v);
    v = (void*)0x0;
    list28.push_back(v);
    v = (void*)0x1;
    list28.push_back(v);
    v = (void*)0x2;
    list28.push_back(v);
    v = (void*)0x4;
    list28.push_back(v);
    v = (void*)0x8;
    list28.push_back(v);
}
