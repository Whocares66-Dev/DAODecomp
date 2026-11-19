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
    std::vector<unsigned int> formats8;
    void ResetPossibleDepthStencilFormats();
};

// FUNCTION: 0x0086D0F0
void CD3DEnumeration::ResetPossibleDepthStencilFormats()
{
    formats8._Tidy(false);
    unsigned int v;
    v = 0x50;
    formats8.push_back(v);
    v = 0x49;
    formats8.push_back(v);
    v = 0x4d;
    formats8.push_back(v);
    v = 0x4b;
    formats8.push_back(v);
    v = 0x4f;
    formats8.push_back(v);
    v = 0x47;
    formats8.push_back(v);
}
