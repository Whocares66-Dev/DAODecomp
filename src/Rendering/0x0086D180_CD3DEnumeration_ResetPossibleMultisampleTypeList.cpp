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
    int pad0[6];
    std::vector<unsigned int> list18;
    void ResetPossibleMultisampleTypeList();
};

// FUNCTION: 0x0086D180
void CD3DEnumeration::ResetPossibleMultisampleTypeList()
{
    list18._Tidy(false);
    unsigned int v;
    v = 0x0;
    list18.push_back(v);
    v = 0x1;
    list18.push_back(v);
    v = 0x2;
    list18.push_back(v);
    v = 0x3;
    list18.push_back(v);
    v = 0x4;
    list18.push_back(v);
    v = 0x5;
    list18.push_back(v);
    v = 0x6;
    list18.push_back(v);
    v = 0x7;
    list18.push_back(v);
    v = 0x8;
    list18.push_back(v);
    v = 0x9;
    list18.push_back(v);
    v = 0xa;
    list18.push_back(v);
    v = 0xb;
    list18.push_back(v);
    v = 0xc;
    list18.push_back(v);
    v = 0xd;
    list18.push_back(v);
    v = 0xe;
    list18.push_back(v);
    v = 0xf;
    list18.push_back(v);
    v = 0x10;
    list18.push_back(v);
}
