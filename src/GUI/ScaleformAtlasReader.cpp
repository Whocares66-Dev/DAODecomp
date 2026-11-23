#pragma inline_depth(0)
// The reader header declares its legacy string and vector layouts.
// Keep the verified string specialization under its standard template name.
#define wstring AtlasWideString
#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include "ECBase/ECString.h"
#include <vector>
#undef wstring
#define vector AtlasNameVector
#include "../../include/ScaleformAtlasReader.h"
#undef vector
#include <sstream>
namespace std {
template<> wistream& wistream::operator>>(float&);
}

class StringMap {
public:
    void* FindOrDefault(void* key);
};

class WideStringStream {
public:
    std::wstringstream stream;
    void* ResetWideStringStream(std::wstring s);
};

// From src/GUI/0x005265E0_ScaleformAtlasReader_ScaleformAtlasReader.cpp
// FUNCTION: 0x005265E0
ScaleformAtlasReader::ScaleformAtlasReader(void* xmlName, void* atlasTable, void* textureNames)
    : XMLParser2::SimpleXMLBuilder(xmlName, (void*)1, (void*)0) {
    this->atlasTable = (ScaleformAtlasMap*)atlasTable;
    this->textureNames = (std::AtlasNameVector<std::wstring>*)textureNames;
}

// From src/GUI/0x00526620_ScaleformAtlasReader_ScaleformAtlasReader.cpp
// FUNCTION: 0x00526620
ScaleformAtlasReader::~ScaleformAtlasReader() {
}

// From src/GUI/0x00526E80_ScaleformAtlasReader_StartElement.cpp
// FUNCTION: 0x00526E80
void ScaleformAtlasReader::StartElement(void* elementName, void* attributes)
{
    if (((ECBase::ECString*)elementName)->operator==(L"AtlasTexture")) {
        std::wstring key(L"Name");
        void* v = ((StringMap*)attributes)->FindOrDefault(&key);
        reinterpret_cast<std::vector<std::AtlasWideString>*>(textureNames)->push_back(*static_cast<std::AtlasWideString*>(v));
    }
    else if (((ECBase::ECString*)elementName)->operator==(L"SourceTexture")) {
        WideStringStream ss;
        {
            std::wstring key(L"OffsetAndScale");
            void* v = ((StringMap*)attributes)->FindOrDefault(&key);
            ss.ResetWideStringStream(*(std::wstring*)v);
        }
        Range5 rec;
        rec.a = 0.0f; rec.b = 0.0f; rec.idx = -1; rec.c = 0.0f; rec.d = 0.0f;
        std::wstring* first = textureNames->first;
        int n = first == 0 ? 0 : (int)(textureNames->last - first);
        rec.idx = n - 1;
        std::wistream* is = &ss.stream;
        is->operator>>(rec.a);
        is->operator>>(rec.b);
        is->operator>>(rec.c);
        is->operator>>(rec.d);
        {
            std::wstring key(L"Name");
            atlasTable->Insert(*(std::wstring*)((StringMap*)attributes)->FindOrDefault(&key), rec);
        }
    }
}