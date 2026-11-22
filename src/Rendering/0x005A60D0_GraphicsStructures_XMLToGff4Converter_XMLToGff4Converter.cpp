// Candidate for 0x005A60D0 GraphicsStructures::XMLToGff4Converter::XMLToGff4Converter.

#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

namespace std {
template<> vector<void*>::vector(unsigned int);
template<> vector<unsigned int>::vector(unsigned int);
}

struct NullRef : Gff4::FlatRef {
    NullRef() { file = 0; }
};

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

struct File : Gff4::File {
    File(unsigned int fileType, unsigned int version);
    ~File();
    // Storage for the full file object embedded in the converter.
    unsigned int storage[0x2b];
};

// The public File view omits the construction and destruction entry points.
#pragma comment(linker, "/alternatename:??0File@GraphicsStructures@@QAE@II@Z=??0File@Gff4@@QAE@II@Z")
#pragma comment(linker, "/alternatename:??1File@GraphicsStructures@@QAE@XZ=??1File@Gff4@@QAE@XZ")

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
    int unkB8;
    float unkBc;
    std::vector<unsigned int> v0c0;
    int unkD0;
    WStringMap<Gff4::FlatRef> wmap;
    File f108;
    File f1b4;
};
}

// FUNCTION: 0x005A60D0
GraphicsStructures::XMLToGff4Converter::XMLToGff4Converter(const char* xml, int size)
    : root(0), f9c(false), f9d(false), unkA0(0), fA4(false),
      v0a8(0), unkB8(0), unkBc(0.0f), v0c0(0), unkD0(0), wmap(NullRef()),
      f108(0x20484d4d, 0x312e3056), f1b4(0x20594850, 0x312e3056)
{
    XMLParser2::ExpatParser parser;
    XML_Document_Node* node = new XML_Document_Node;
    void* rootBuilder = node;
    bool ok = parser.Parse(xml, size, rootBuilder);
    if (ok) {
        int* p = new int(0);
        root = p;
        int value = (int)node->children[0];
        *(int*)root = value;
    }
}
