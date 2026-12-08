// The original translation unit of the object 0x00852730..0x00852850 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "XMLParser3000/XMLNodeBuilder.h"

extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

#include "ECMemory/ECMemory.h"

// From src/Resources/0x00852730_XMLParser3000_XMLNodeBuilder_XMLNodeBuilder.cpp
// FUNCTION: 0x00852730
XMLParser3000::XMLNodeBuilder::XMLNodeBuilder()
{
    XMLNodeBuilder_data.capacity = 0;
    XMLNodeBuilder_data.length = 0;
    XMLNodeBuilder_data.buffer = 0;
}

// From src/Resources/0x00852750_XMLParser3000_XMLNodeBuilder_AppendText.cpp
// FUNCTION: 0x00852750
void XMLParser3000::XMLNodeBuilder::AppendText(void *text, int count)
{
    int len = XMLNodeBuilder_data.length + count;
    if ((unsigned int)XMLNodeBuilder_data.capacity < (unsigned int)(len + 1))
    {
        int cap = len * 2;
        unsigned short *dst = new unsigned short[cap];
        XMLNodeBuilder_data.capacity = cap;
        if (XMLNodeBuilder_data.buffer != 0)
        {
            memcpy(dst, XMLNodeBuilder_data.buffer, XMLNodeBuilder_data.length * 2);
            ::operator delete(XMLNodeBuilder_data.buffer);
        }
        XMLNodeBuilder_data.buffer = dst;
    }
    memcpy(XMLNodeBuilder_data.buffer + XMLNodeBuilder_data.length, text, count * 2);
    XMLNodeBuilder_data.length += count;
    XMLNodeBuilder_data.buffer[XMLNodeBuilder_data.length] = 0;
}

// From
// src/Resources/0x008527E0_XMLParser3000_XMLNodeBuilder_EndChildElement.cpp
// FUNCTION: 0x008527E0
bool XMLParser3000::XMLNodeBuilder::EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child, bool *handled)
{
    *handled = 1;
    return false;
}

// FUNCTION: 0x008527F0
void XMLParser3000::TextBuffer::Release()
{
    capacity = 0;
    length = 0;
    ECMemory::Free(buffer);
    buffer = 0;
}

// From src/Resources/0x00852820_XMLParser3000_XMLNodeBuilder_XMLNodeBuilder.cpp
// FUNCTION: 0x00852820
XMLParser3000::XMLNodeBuilder::~XMLNodeBuilder()
{
    XMLNodeBuilder_data.Release();
}

void *XMLParser3000::XMLNodeBuilder::StartChildElement(const wchar_t *, XMLParser2::XMLAttributes *)
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void XMLParser3000::XMLNodeBuilder::EndElement(wchar_t const *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void XMLParser3000::XMLNodeBuilder::ReadAttributes(XMLParser2::XMLAttributes *)
{
}
