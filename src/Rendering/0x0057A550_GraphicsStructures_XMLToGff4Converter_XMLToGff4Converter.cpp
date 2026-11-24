void __cdecl operator delete(void*) throw();
namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template <class T>
struct vector {
    T* first;
    T* last;
    T* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
class FlatFile {
public:
    int pad[0x2b];
    ~FlatFile();
};
}

namespace Stub {
struct ListAndString {
    int pad[13];
    ~ListAndString();
};
}


namespace GraphicsStructures {
struct RawBuf {
    void* first;
    void* last;
    void* end;
    int pad;
    ~RawBuf() throw() {
        if (first != 0) {
            ::operator delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
};

class XMLToGff4Converter {
public:
    ~XMLToGff4Converter();
    void* root;
    int pad0;
    std::wstring s08;
    std::wstring s24;
    std::wstring s40;
    int pad1;
    RawBuf b60;
    RawBuf b70;
    RawBuf b80;
    RawBuf b90;
    int pad5[2];
    std::vector<void*> v0a8;
    int pad6[3];
    std::vector<void*> v0c0;
    int pad7[2];
    Stub::ListAndString l0d4;
    Gff4::FlatFile f108;
    Gff4::FlatFile f1b4;
};
}

// FUNCTION: 0x0057A550
GraphicsStructures::XMLToGff4Converter::~XMLToGff4Converter()
{
}
