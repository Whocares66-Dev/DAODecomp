#include "../../include/GraphicsStructures/MorphBuilderXML.h"

extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
wstring(const wchar_t* s);
void operator=(const wstring& other);
unsigned int find(const wchar_t* s, unsigned int pos);
};
}

namespace GraphicsStructures {
class MorphPartXMLBuilder : public XMLParser3000::XMLNodeBuilder { public: std::wstring morphName; MorphPartXMLBuilder(); virtual ~MorphPartXMLBuilder(); virtual void ReadAttributes(void* attributeMap); };
class MorphNodeXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    int pad0[(0x68 - 0x10) / 4];
    MorphNodeXMLBuilder(void* owner);
};
}

namespace std {
template<class T> class vector {
public:
    void push_back(void* value);
};
}

class StringList {
public:
    bool Contains(void* str);
};

namespace GraphicsStructures { class Morph { public: class NodeInfo { public: void CopyFields_0x04_0x20(const void* other); }; int pad[0x180 / 4]; Morph(void* manager, int mostDerived); bool Load(void* pair); }; }

namespace stdext {
template<class K, class V> class hash_map {
public:
    bool count(void* key);
    V* operator[](void* key);
    V& operator[](const K& key);
};
}

class ChildNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18();
};

class Resources {
public:
    int Size();
    void* Data();
};



struct MorphSource {
    void* data;
    int size;
};

void* operator_new(unsigned int size);

void* operator new(unsigned int size);

void operator delete(void* p);



namespace ECBase {
struct ECString {
    std::wstring Left(unsigned int count);
};
}

extern std::wstring g_morphNameAttribute;

extern const wchar_t g_morphBuilderMorExtension[];



// From src/Rendering/0x00587BD0_GraphicsStructures_MorphBuilderXML_MorphBuilderXML.cpp
// FUNCTION: 0x00587BD0
GraphicsStructures::MorphBuilderXML::MorphBuilderXML(void* owner)
    : unk10(0), owner(owner), unk18(0)
{
}

// From src/Rendering/0x00587C00_GraphicsStructures_MorphBuilderXML_MorphBuilderXML.cpp
// FUNCTION: 0x00587C00
GraphicsStructures::MorphBuilderXML::~MorphBuilderXML()
{
    unk10 = 0;
    unk18 = 0;
}

// From src/Rendering/0x00587C20_GraphicsStructures_MorphBuilderXML_TakeMorph.cpp
// FUNCTION: 0x00587C20
void* GraphicsStructures::MorphBuilderXML::TakeMorph()
{
    void* p = unk10;
    unk10 = 0;
    unk18 = 0;
    return p;
}

// From src/Rendering/0x005890F0_GraphicsStructures_MorphBuilderXML_StartChildElement.cpp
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

// From src/Rendering/0x005899A0_GraphicsStructures_MorphBuilderXML_EndChildElement.cpp
// FUNCTION: 0x005899A0
bool GraphicsStructures::MorphBuilderXML::EndChildElement(const wchar_t* name, void* child, bool* done)
{
    if (_wcsicmp(name, L"Morph") == 0) {
        *done = false;
        if (unk18 == 1) {
            unk18 = 2;
            return true;
        }
    } else {
        if (_wcsicmp(name, L"Part") == 0) {
            *done = true;
            char* c = (char*)child;
            if (*(int*)(c + 0x24) == 0 || !((StringList*)(unk10 + 0x90))->Contains(c + 0x10)) {
                ((std::vector<std::wstring>*)(unk10 + 0x90))->push_back(c + 0x10);
            }
            return true;
        }
        if (_wcsicmp(name, L"TintFile") == 0) {
            *done = true;
            ((std::vector<std::wstring>*)(unk10 + 0xa0))->push_back((char*)child + 0x10);
            return true;
        }
        if (_wcsicmp(name, L"MeshHierarchy") == 0) {
            *done = true;
            char* c = (char*)child;
            if (*(c + 0x64) != 0) {
                if (!((stdext::hash_map<std::wstring, GraphicsStructures::Morph::NodeInfo>*)(unk10 + 0x24))->count(c + 0x34)) {
                    stdext::hash_map<std::wstring, GraphicsStructures::Morph::NodeInfo>* m = (stdext::hash_map<std::wstring, GraphicsStructures::Morph::NodeInfo>*)(unk10 + 0x24);
                    GraphicsStructures::Morph::NodeInfo* n = m->operator[](c + 0x34);
                    void* other = ((ChildNode*)child)->vf18();
                    n->CopyFields_0x04_0x20(other);
                }
            }
            return true;
        }
    }
    return false;
}

// From src/Rendering/0x00589B20_GraphicsStructures_MorphBuilderXML_Load.cpp
// FUNCTION: 0x00589B20
bool GraphicsStructures::MorphBuilderXML::Load(const void* resourceHandle)
{
    if (*(const int*)resourceHandle == 0) {
        return false;
    }
    Resources* r = (Resources*)resourceHandle;
    int size = r->Size();
    MorphSource src;
    src.data = r->Data();
    src.size = size;
    return ((Morph*)this)->Load(&src);
}

// From src/Rendering/0x00589B70_GraphicsStructures_MorphBuilderXML_ReadAttributes.cpp
// FUNCTION: 0x00589B70
void GraphicsStructures::MorphBuilderXML::ReadAttributes(void* attributeMap)
{
    unk10 = (char*)new GraphicsStructures::Morph(owner, 1);
    if (unk10 == 0) {
        unk18 = 3;
        return;
    }
    std::wstring* name = &((stdext::hash_map<std::wstring, std::wstring>*)attributeMap)->operator[](g_morphNameAttribute);
    ((std::wstring*)((char*)unk10 + 8))->operator=(*name);
    unsigned int pos = ((std::wstring*)((char*)unk10 + 8))->find(g_morphBuilderMorExtension, 0);
    if (pos != 0xffffffff) {
        ((std::wstring*)((char*)unk10 + 8))->operator=(((ECBase::ECString*)((char*)unk10 + 8))->Left(pos));
    }
}

