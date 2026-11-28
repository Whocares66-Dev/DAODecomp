void __cdecl operator delete(void *) throw();
#include "XMLParser2/SimpleXMLBuilderHelper.h"
#include "ECFileAccess/FileAccess.h" // verified class header (tools/adopt.py)

namespace ECMemory
{
}

extern int DAT_00af046c;

extern int DAT_00af0458;

extern int DAT_00af0444;

namespace ECFileAccess
{
}

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);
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
