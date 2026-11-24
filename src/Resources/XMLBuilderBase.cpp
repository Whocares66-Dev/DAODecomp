#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// The exe has the pool string's (pointer, count) constructor out of line (0x004C2540).
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(
    const wchar_t* text, ECBase::PoolString::size_type count);
#include "../../include/XMLParser2/XMLBuilderBase.h"

void __cdecl XML_SetUserData(void* parser, void* userData);

void __cdecl XML_SetElementHandler(void* parser, void* start, void* end);

void __cdecl XML_SetCharacterDataHandler(void* parser, void* handler);

bool __cdecl XML_ParserReset(void* parser, void* encodingName);

namespace XMLParser2 {
class XMLParserFactory {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void* vf8();
};
}

namespace std {
template<> class basic_stringstream<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > : public ios_base {
public:
    basic_stringstream();
    void* ResetWideStringStream(ECBase::PoolString s);
    int pad[(0x88 - sizeof(ios_base)) / 4];
};
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    void* operator[](void* key);
    char buf[0x60];
};
}

namespace Online {
class NameValueMap : public stdext::hash_map<ECBase::ECString, ECBase::ECString> {
public:
    NameValueMap(ECBase::ECString);
};
}

namespace XMLParser2 {
class XMLAttributes : public Online::NameValueMap {
public:
    __forceinline XMLAttributes() : Online::NameValueMap(ECBase::ECString()) {}
    ~XMLAttributes();
};
}

// From src/Resources/0x00472490_XMLParser2_XMLBuilderBase_CharacterDataCallback.cpp
// FUNCTION: 0x00472490
void __cdecl XMLParser2::XMLBuilderBase::CharacterDataCallback(void* userData, void* a, void* b)
{
    ((XMLParser2::XMLBuilderBase*)userData)->Characters(a, (int)b);
}

// From src/Resources/0x005076E0_XMLParser2_XMLBuilderBase_EndElementCallback.cpp
// FUNCTION: 0x005076E0
void __cdecl XMLParser2::XMLBuilderBase::EndElementCallback(void* userData, void* name)
{
    ((XMLParser2::XMLBuilderBase*)userData)->EndElement((unsigned short*)name);
}

// From src/Resources/0x008523F0_XMLParser2_XMLBuilderBase_StartElementCallback.cpp
// FUNCTION: 0x008523F0
void __cdecl XMLParser2::XMLBuilderBase::StartElementCallback(void* userData, void* name, void* attributes)
{
    ((XMLParser2::XMLBuilderBase*)userData)->StartElement(name, attributes);
}

// From src/Resources/0x00852410_XMLParser2_XMLBuilderBase_EndElement.cpp
// FUNCTION: 0x00852410
void XMLParser2::XMLBuilderBase::EndElement(unsigned short* name)
{
    vf14(ECBase::ECString((const wchar_t*)name));
}

// From src/Resources/0x00852480_XMLParser2_XMLBuilderBase_XMLBuilderBase.cpp
// FUNCTION: 0x00852480
XMLParser2::XMLBuilderBase::XMLBuilderBase(void* parser) {
    if (parser != 0) {
        parserData = ((XMLParserFactory*)parser)->vf8();
        XML_ParserReset(parserData, 0);
        XML_SetUserData(parserData, this);
        XML_SetElementHandler(parserData, StartElementCallback, EndElementCallback);
        XML_SetCharacterDataHandler(parserData, CharacterDataCallback);
        return;
    }
    parserData = 0;
}

#pragma inline_depth(0)
// From src/Resources/0x00852530_XMLParser2_XMLBuilderBase_Characters.cpp
// FUNCTION: 0x00852530
void XMLParser2::XMLBuilderBase::Characters(void* text, int length) {
    std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > ss;
    ss.ResetWideStringStream(ECBase::PoolString((const wchar_t*)text, length));
    this->vf18(&ss);
}

#pragma inline_depth(255)
// From src/Resources/0x008525E0_XMLParser2_XMLBuilderBase_StartElement.cpp
// FUNCTION: 0x008525E0
void XMLParser2::XMLBuilderBase::StartElement(void* name, void* attributes)
{
    XMLAttributes map;
    unsigned short** attrs = (unsigned short**)attributes;
    for (int i = 0; attrs[i] != 0; i += 2) {
        ECBase::ECString key((const wchar_t*)attrs[i]);
        ECBase::ECString* v = (ECBase::ECString*)map.operator[](&key);
        v->Assign((const wchar_t*)attrs[i + 1]);
    }
    this->vf10(&ECBase::ECString((const wchar_t*)name), &map);
}

