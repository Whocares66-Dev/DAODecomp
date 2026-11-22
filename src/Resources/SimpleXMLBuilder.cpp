#include "../../include/XMLParser2/SimpleXMLBuilder.h"
// Isolate the verified header's CRT declarations from the consolidated legacy containers.
#define std ECStringStd
#include "ECBase/ECString.h"
#undef std

void operator_delete(void* p);

namespace XMLParser2 {
__declspec(noinline) void __cdecl DestroyXMLParser(XMLParserBase* parser)
{
    if (parser != 0) {
        delete parser;
    }
}
}



// From src/Resources/0x00852060_XMLParser2_SimpleXMLBuilder_Parse.cpp
// FUNCTION: 0x00852060
bool XMLParser2::SimpleXMLBuilder::Parse()
{
    if (parser != 0) {
        if (parser->Parse()) {
            return true;
        }
    }
    return false;
}

// From src/Resources/0x008521D0_XMLParser2_SimpleXMLBuilder_SimpleXMLBuilder.cpp
// FUNCTION: 0x008521D0
XMLParser2::SimpleXMLBuilder::~SimpleXMLBuilder()
{
    XMLParser2::DestroyXMLParser(unkC);
    operator_delete(GetUnk4());
}

// From src/Resources/0x00852280_XMLParser2_SimpleXMLBuilder_EndElement.cpp
// FUNCTION: 0x00852280
void XMLParser2::SimpleXMLBuilder::EndElement(unsigned short* name)
{
    XMLBuilderBase::EndElement(name);
    if (!stack.empty()) {
        if (reinterpret_cast<ECBase::ECString*>(stack.back())->operator==(reinterpret_cast<const wchar_t*>(name))) {
            stack.pop_back();
        }
    }
}

// From src/Resources/0x008522E0_XMLParser2_SimpleXMLBuilder_SimpleXMLBuilder.cpp
// FUNCTION: 0x008522E0
XMLParser2::SimpleXMLBuilder::SimpleXMLBuilder(void* arg1, void* arg2, void* arg3)
    : SimpleXMLBuilderHelper(arg1, arg2), XMLBuilderBase((void*)unk0C),
      text(*static_cast<std::wstring*>(arg1)), stack(0) {
}

// From src/Resources/0x00852370_XMLParser2_SimpleXMLBuilder_StartElement.cpp
// FUNCTION: 0x00852370
void XMLParser2::SimpleXMLBuilder::StartElement(unsigned short* name, unsigned short** attributes)
{
    {
        std::wstring tmp(name);
        stack.push_back(tmp);
    }
    XMLBuilderBase::StartElement(name, attributes);
}
