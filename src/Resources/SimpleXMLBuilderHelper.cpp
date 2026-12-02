// The original translation unit of the object 0x00852030..0x008521D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

void __cdecl operator delete(void *) throw();

#include "XMLParser2/SimpleXMLBuilderHelper.h"
#include "ECFileAccess/FileAccess.h" // verified class header (tools/adopt.py)

extern int DAT_00af046c;

extern int DAT_00af0458;

extern int DAT_00af0444;

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

}

#include "XMLParser2/SimpleXMLBuilder.h"

namespace XMLParser2
{
void __cdecl DestroyXMLParser(IXMLParser *parser); // 0x00851640

}

// From
// src/Resources/0x00852030_XMLParser2_SimpleXMLBuilderHelper_SimpleXMLBuilderHelper.cpp
// FUNCTION: 0x00852030
XMLParser2::SimpleXMLBuilderHelper::~SimpleXMLBuilderHelper()
{
    void *p = xmlFileBuffer;
    if (p)
    {
        ::operator delete(p);
        xmlFileBuffer = 0;
    }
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
// src/Resources/0x00852080_XMLParser2_SimpleXMLBuilderHelper_SimpleXMLBuilderHelper.cpp
// FUNCTION: 0x00852080
XMLParser2::SimpleXMLBuilderHelper::SimpleXMLBuilderHelper(void *name, bool fromResources) : xmlFileBuffer(0)
{
    xmlParser = 0;
    if (fromResources == true)
    {
        xmlResource = Resources::Find(name, DAT_00af046c);
        if (xmlResource.ptr != 0)
        {
            xmlParser = XMLParser2::CreateXMLParser(xmlResource.Data(), xmlResource.Size());
        }
    }
    else
    {
        ECFileAccess::FileAccess f(name, DAT_00af0444, DAT_00af0458, 2);
        if (f.handle != (void *)-1)
        {
            unsigned int sz = f.Size();
            xmlFileBuffer = ::operator new(sz);
            f.Read(xmlFileBuffer, 1, sz);
            if (xmlFileBuffer != 0 && sz > 0)
            {
                xmlParser = XMLParser2::CreateXMLParser(xmlFileBuffer, sz);
            }
        }
    }
}
