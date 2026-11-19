// Candidate for 0x005265E0 ScaleformAtlasReader::ScaleformAtlasReader.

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
    SimpleXMLBuilder(void* arg1, void* arg2, void* arg3);  // 0x008522E0
    virtual ~SimpleXMLBuilder();
    virtual bool Parse();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
};

}  // namespace XMLParser2

class ScaleformAtlasReader : public XMLParser2::SimpleXMLBuilder {
public:
    ScaleformAtlasReader(void* xmlName, void* atlasTable, void* textureNames);
    virtual ~ScaleformAtlasReader() {}
    virtual void StartElement(void* name, void* attributes);
    char pad0[0x44 - sizeof(XMLParser2::SimpleXMLBuilder)];
    void* atlasTable;   // +0x44
    void* textureNames; // +0x48
};

// FUNCTION: 0x005265E0
ScaleformAtlasReader::ScaleformAtlasReader(void* xmlName, void* atlasTable, void* textureNames)
    : XMLParser2::SimpleXMLBuilder(xmlName, (void*)1, (void*)0) {
    this->atlasTable = atlasTable;
    this->textureNames = textureNames;
}
