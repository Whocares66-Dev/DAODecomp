#pragma once

#include <windows.h>

namespace XMLParser2 {
class SimpleXMLBuilderHelper {
public:
    virtual ~SimpleXMLBuilderHelper();
    int unk04;
    int unk08;
    int unk0C;
};
}

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
}

namespace XMLParser2 {
class XMLBuilderBase : public IBuilder {
public:
    virtual void CharacterData(const wchar_t* text, int count);
    virtual void StartElement(void* name, void* attributes);
    virtual void vf14(int a);
    virtual void vf18(int a);
};
}

namespace XMLParser2 {
class SimpleXMLBuilder : private SimpleXMLBuilderHelper, public XMLBuilderBase {
public:
    SimpleXMLBuilder(void* arg1, void* arg2, void* arg3);  // 0x008522E0
    virtual ~SimpleXMLBuilder();
    virtual bool Parse();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
};
}


namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& s);
    ~wstring();
};
}

namespace std {
template<class T>
class vector {
public:
    int pad;
    T* first; T* last; T* end;
    ~vector();
    void push_back(const T& value);
};
}

struct Range5 {
    int idx;
    float a, b, c, d;
};

class ScaleformAtlasMap {
public:
    bool Insert(const std::wstring& name, const Range5& record);
};

class ScaleformAtlasReader : public XMLParser2::SimpleXMLBuilder {
public:
    virtual ~ScaleformAtlasReader();
    virtual void StartElement(void* elementName, void* attributes);  // override slot 4 of the table at +16, matched, 0x00526E80
    ScaleformAtlasReader(void* xmlName, void* atlasTable, void* textureNames);
    char pad0[0x44 - sizeof(XMLParser2::SimpleXMLBuilder)];
    ScaleformAtlasMap* atlasTable;
    std::vector<std::wstring>* textureNames;
};


