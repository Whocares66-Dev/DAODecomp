#include <windows.h>

extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    int unk4[3];
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
};
}

namespace GraphicsStructures {

class MorphPartXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    std::wstring morphName;
    MorphPartXMLBuilder();
    virtual ~MorphPartXMLBuilder();
    virtual void ReadAttributes(void* attributeMap);
};

class MorphNodeXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    int pad0[(0x68 - 0x10) / 4];
    MorphNodeXMLBuilder(void* owner);
};

class MorphBuilderXML : public XMLParser3000::XMLNodeBuilder {
public:
    MorphBuilderXML(void* owner);
    virtual void* TakeMorph();
    virtual ~MorphBuilderXML();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    void* unk10;
    void* owner;
    int unk18;
};

}

// FUNCTION: 0x005890F0
void* GraphicsStructures::MorphBuilderXML::StartChildElement(const wchar_t* name, void* attributeMap)
{
    if (_wcsicmp(name, L"Morph") == 0) {
        if (unk18 == 0) {
            unk18 = 1;
            ReadAttributes(attributeMap);
            return this;
        }
    }
    else if (_wcsicmp(name, L"Part") == 0) {
        if (unk18 == 1) {
            MorphPartXMLBuilder* p = new MorphPartXMLBuilder();
            p->ReadAttributes(attributeMap);
            p->ReadAttributes(attributeMap);
            return p;
        }
    }
    else if (_wcsicmp(name, L"TintFile") == 0) {
        if (unk18 == 1) {
            MorphPartXMLBuilder* p = new MorphPartXMLBuilder();
            p->ReadAttributes(attributeMap);
            p->ReadAttributes(attributeMap);
            return p;
        }
    }
    else if (_wcsicmp(name, L"MeshHierarchy") == 0 && unk18 == 1) {
        MorphNodeXMLBuilder* p = new MorphNodeXMLBuilder(owner);
        if (p == 0) {
            unk18 = 3;
            char* base = (char*)unk10;
            if (base != 0) {
                XMLParser3000::XMLNodeBuilder* t = (XMLParser3000::XMLNodeBuilder*)(base + 4 + *(int*)(*(char**)(base + 4) + 4));
                __assume(t != 0);
                delete t;
            }
            unk10 = 0;
        }
        else {
            p->ReadAttributes(attributeMap);
            return p;
        }
    }
    return 0;
}
