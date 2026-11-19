namespace std {
template<class T> struct vector {
    T* first; T* last; T* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class CD3DEnumeration {
public:
    CD3DEnumeration();
    int pad0[2];
    std::vector<void*> list8;
    int pad1[1];
    std::vector<void*> list18;
    int pad2[1];
    std::vector<void*> list28;
    int pad3[0x5c / 4 - 0x28 / 4 - 3];
    std::vector<void*> list5c;
    void ClearAdapterInfoList();
    ~CD3DEnumeration();
    static CD3DEnumeration* Get();
};

// FUNCTION: 0x0086DF60
CD3DEnumeration* CD3DEnumeration::Get()
{
    static CD3DEnumeration s_instance;
    return &s_instance;
}
