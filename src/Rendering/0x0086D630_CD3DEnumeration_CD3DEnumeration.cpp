namespace std {
template<class T> struct vector {
    T* first; T* last; T* end;
    vector(unsigned int count);
    void _Tidy(bool built) throw();
    void push_back(const T& v);
    ~vector() { _Tidy(false); }
};
}

class D3DDriver {
public:
    class D3DDisplaySettings {
    public:
        void SetFlags(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    };
};

class CD3DEnumeration {
public:
    CD3DEnumeration();
    int unk0;
    int unk4;
    std::vector<unsigned int> formats8;
    int pad1[1];
    std::vector<unsigned int> list18;
    int pad2[1];
    std::vector<void*> list28;
    int unk34;
    unsigned char unk38;
    char pad39[7];
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    std::vector<unsigned short> list5c;
    void ResetPossibleDepthStencilFormats();
    void ResetPossibleMultisampleTypeList();
    void ResetPossiblePresentIntervalList();
};

// FUNCTION: 0x0086D630
CD3DEnumeration::CD3DEnumeration()
    : formats8(0), list18(0), list28(0), list5c(0)
{
    unk0 = 0;
    unk4 = 0;
    unk38 = 1;
    unk40 = 800;
    unk48 = 600;
    unk44 = -1;
    unk4c = -1;
    unk50 = 0;
    unk54 = -1;
    unk58 = 0xffff;
    ResetPossibleDepthStencilFormats();
    ResetPossibleMultisampleTypeList();
    ResetPossiblePresentIntervalList();
    ((D3DDriver::D3DDisplaySettings*)this)->SetFlags(1, 1, 1, 0);
}
