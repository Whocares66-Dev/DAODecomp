// Candidate for 0x005A60D0 GraphicsStructures::XMLToGff4Converter::XMLToGff4Converter.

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
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
class FlatRef { public: int a, b, c; FlatRef() : a(0) {} };
class File {
public:
    File(unsigned int platform, unsigned int fileType);
    ~File();
    int pad[0x2b];
};
}

template <class T>
class WStringMap {
public:
    WStringMap(T v);
    ~WStringMap();
    int pad[0x0d];
};

namespace Stub {
struct ListAndString {
    int pad[13];
    ~ListAndString();
};
}

namespace XMLParser2 {
class ExpatParser {
public:
    ExpatParser();
    ~ExpatParser();
    bool Parse(const char* buffer, int length, void* rootBuilder);
    int unk4;
    int pad[4];
};
}

class XML_Document_Node {
public:
    XML_Document_Node();
    unsigned int pad0[0x10];
    int* v40;
    int* v44;
    int pad48[8];
};

void __cdecl operator_delete(void* p) throw();
void* __cdecl operator_new(unsigned int size);
void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
struct RawBuf {
    void* first;
    void* last;
    void* end;
    int pad;
    RawBuf() : first(0), last(0), end(0) {}
    ~RawBuf() {
        if (first != 0) {
            operator_delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
};

class XMLToGff4Converter {
public:
    XMLToGff4Converter(const char* xml, int size);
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
    struct Buf90 { void* first; void* last; void* end; Buf90() : first(0), last(0), end(0) {} ~Buf90() { if (first) operator_delete(first); } } b90;
    bool f9c;
    bool f9d;
    int unkA0;
    bool fA4;
    std::vector<void*> v0a8;
    int unkB4;
    int unkB8;
    float unkBc;
    std::vector<unsigned int> v0c0;
    int unkCc;
    int unkD0;
    WStringMap<Gff4::FlatRef> wmap;
    Gff4::File f108;
    Gff4::File f1b4;
};
}

// FUNCTION: 0x005A60D0
GraphicsStructures::XMLToGff4Converter::XMLToGff4Converter(const char* xml, int size)
    : root(0), f9c(false), f9d(false), unkA0(0), fA4(false),
      v0a8(0), unkB8(0), unkBc(0.0f), v0c0(0), unkD0(0), wmap(Gff4::FlatRef()),
      f108(0x20484d4d, 0x312e3056), f1b4(0x20594850, 0x312e3056)
{
    XMLParser2::ExpatParser parser;
    XML_Document_Node* node = new XML_Document_Node;
    void* rootBuilder = node;
    bool ok = parser.Parse(xml, size, rootBuilder);
    if (ok) {
        int* p = new int(0);
        root = p;
        if (node->v40 == 0 || (unsigned)(node->v44 - node->v40) <= 0) {
            _invalid_parameter_noinfo();
        }
        int value = *node->v40;
        *(int*)root = value;
    }
}
