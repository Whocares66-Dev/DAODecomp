#include "XMLParser2/SimpleXMLBuilder.h"

namespace XMLParser2
{
void __cdecl DestroyXMLParser(IXMLParser *parser); // 0x00851640
}

// From src/Resources/0x00852060_XMLParser2_SimpleXMLBuilder_Parse.cpp
// FUNCTION: 0x00852060
bool XMLParser2::SimpleXMLBuilder::Parse()
{
    if (xmlParser != 0)
    {
        if (xmlParser->Parse())
        {
            return true;
        }
    }
    return false;
}

// From
// src/Resources/0x008521D0_XMLParser2_SimpleXMLBuilder_SimpleXMLBuilder.cpp
// FUNCTION: 0x008521D0
XMLParser2::SimpleXMLBuilder::~SimpleXMLBuilder()
{
    XMLParser2::DestroyXMLParser(xmlParser);
    void *p = xmlFileBuffer;
    ::operator delete(p);
}

// From src/Resources/0x00852280_XMLParser2_SimpleXMLBuilder_EndElement.cpp
// FUNCTION: 0x00852280
void XMLParser2::SimpleXMLBuilder::EndElement(unsigned short *name)
{
    XMLBuilderBase::EndElement(name);
    if (!stack.empty())
    {
        if (stack.Back() == reinterpret_cast<const wchar_t *>(name))
        {
            stack.pop_back();
        }
    }
}

// From
// src/Resources/0x008522E0_XMLParser2_SimpleXMLBuilder_SimpleXMLBuilder.cpp
// FUNCTION: 0x008522E0
XMLParser2::SimpleXMLBuilder::SimpleXMLBuilder(void *arg1, bool arg2, void *arg3)
    : SimpleXMLBuilderHelper(arg1, arg2), XMLBuilderBase(xmlParser), text(*static_cast<ECBase::ECString *>(arg1)),
      stack(0)
{
}

// From src/Resources/0x00852370_XMLParser2_SimpleXMLBuilder_StartElement.cpp
// FUNCTION: 0x00852370
void XMLParser2::SimpleXMLBuilder::StartElement(unsigned short *name, unsigned short **attributes)
{
    stack.push_back(reinterpret_cast<const wchar_t *>(name));
    XMLBuilderBase::StartElement(name, attributes);
}
