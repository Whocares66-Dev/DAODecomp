// Candidate for 0x0050F540 Graphics::MaterialArtVector4f::SetDefault.

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(float x, float y, float z, float w);
    float x, y, z, w;
};
}

namespace std {
template<class T>
struct vector {
    vector(unsigned int count);
    int pad[4];
    void Clear(bool release);
    void push_back(const void* value);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};

struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};

struct ios_base {
    ~ios_base();
};

template<class T>
struct char_traits {};

template<class C, class T>
struct basic_istream : ios_base {
    basic_istream& operator>>(float& value);
};

struct basic_stringstream : basic_istream<wchar_t, char_traits<wchar_t> > {
    int pad[0x22];
    basic_stringstream();
    char FUN_004D29D0();
    void* ResetWideStringStream(wstring s);
};
}

namespace Graphics {
class MaterialArtVector4f {
public:
    virtual void GetValuePointer();
    virtual ~MaterialArtVector4f();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void GetType();
    virtual void SetDefault(void* text);
    virtual bool Validate();
    unsigned char flag4;
    char pad5[15];
    std::vector<void*> items;
    unsigned char flag24;
};
}

// FUNCTION: 0x0050F540
void Graphics::MaterialArtVector4f::SetDefault(void* text)
{
    this->flag4 = 1;
    std::basic_stringstream ss;
    this->items.Clear(false);
    if (((std::wstring*)text)->pad[5] != 0) {
        ss.ResetWideStringStream(*(std::wstring*)text);
        while (ss.FUN_004D29D0() != 1) {
            Math::VectorUA4f v(0.0f, 0.0f, 0.0f, 0.0f);
            ss >> v.x;
            ss >> v.y;
            ss >> v.z;
            ss >> v.w;
            this->items.push_back(&v);
        }
    }
}
