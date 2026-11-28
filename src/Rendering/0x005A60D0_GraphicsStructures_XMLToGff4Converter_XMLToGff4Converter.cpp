void __cdecl operator delete(void *) throw();
// Candidate for 0x005A60D0
// GraphicsStructures::XMLToGff4Converter::XMLToGff4Converter.

#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"
#include "WStringMap.h"

namespace std
{
template <> vector<void *>::vector(unsigned int);
}

struct NullRef : Gff4::FlatRef
{
    NullRef()
    {
        file = 0;
    }
};

namespace Stub
{
struct ListAndString
{
    int pad[13];
    ~ListAndString();
};
} // namespace Stub

namespace XMLParser2
{
class ExpatParser
{
  public:
    ExpatParser();
    ~ExpatParser();
    bool Parse(const char *buffer, int length, void *rootBuilder);
    int unk4;
    int pad[4];
};
} // namespace XMLParser2

void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures
{
struct RawBuf
{
    void *first;
    void *last;
    void *end;
    int pad;
    RawBuf() : first(0), last(0), end(0)
    {
    }
    ~RawBuf()
    {
        if (first != 0)
        {
            ::operator delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
};

class XMLToGff4Converter
{
  public:
    XMLToGff4Converter(const char *xml, int size);
    ~XMLToGff4Converter();
    void *root;
    int pad0;
    ECBase::ECString s08;
    ECBase::ECString s24;
    ECBase::ECString s40;
    int pad1;
    RawBuf b60;
    RawBuf b70;
    RawBuf b80;
    struct Buf90
    {
        void *first;
        void *last;
        void *end;
        Buf90() : first(0), last(0), end(0)
        {
        }
        ~Buf90()
        {
            if (first)
                ::operator delete(first);
        }
    } b90;
    bool f9c;
    bool f9d;
    int unkA0;
    bool fA4;
    std::vector<void *> v0a8;
    int unkB8;
    float shapeVolume;
    ECBase::ECDynArray<unsigned int> v0c0;
    int boneIndexCount;
    WStringMap<Gff4::FlatRef> wmap;
    Gff4::FlatFile f108;
    Gff4::FlatFile f1b4;
};
} // namespace GraphicsStructures

// FUNCTION: 0x005A60D0
GraphicsStructures::XMLToGff4Converter::XMLToGff4Converter(const char *xml, int size)
    : root(0), f9c(false), f9d(false), unkA0(0), fA4(false), v0a8(0), unkB8(0), shapeVolume(0.0f), v0c0(0),
      boneIndexCount(0), wmap(NullRef()), f108(0x20484d4d, 0x312e3056), f1b4(0x20594850, 0x312e3056)
{
    XMLParser2::ExpatParser parser;
    XML_Document_Node *node = new XML_Document_Node;
    void *rootBuilder = node;
    bool ok = parser.Parse(xml, size, rootBuilder);
    if (ok)
    {
        int *p = new int(0);
        root = p;
        int value = (int)node->children[0];
        *(int *)root = value;
    }
}
