// Candidate for 0x00526620 ScaleformAtlasReader::~ScaleformAtlasReader. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace XMLParser2 {

class SimpleXMLBuilderHelper {
public:
    virtual ~SimpleXMLBuilderHelper();
    int unk04;
    int unk08;
    int unk0C;
};

class IBuilder {
public:
    virtual ~IBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void Characters(const wchar_t* text, int count) = 0;
};

class XMLBuilderBase : public IBuilder {
public:
    virtual void Characters(const wchar_t* text, int count);
    virtual void StartElement(void* name, void* attributes);
    virtual void vf14(int a);
    virtual void vf18(int a);
};

class SimpleXMLBuilder : public SimpleXMLBuilderHelper, public XMLBuilderBase {
public:
    virtual ~SimpleXMLBuilder();
    virtual bool Parse();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
};

}  // namespace XMLParser2

class ScaleformAtlasReader : public XMLParser2::SimpleXMLBuilder {
public:
    virtual ~ScaleformAtlasReader();
    virtual void StartElement(void* name, void* attributes);
    char pad0[0x44 - sizeof(XMLParser2::SimpleXMLBuilder)];
    void* atlasTable;   // +0x44
    void* textureNames; // +0x48
};

// FUNCTION: 0x00526620
ScaleformAtlasReader::~ScaleformAtlasReader() {
}
