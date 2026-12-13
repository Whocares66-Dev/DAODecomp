// The original translation unit of the object 0x00852730..0x00852850 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "XMLParser3000/XMLNodeBuilder.h"
#include <new>
#include <string.h>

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
void XMLParser3000::XMLNodeBuilder::AppendText(const wchar_t *text, int count)
{
    const unsigned characters = count;
    const unsigned len = XMLNodeBuilder_data.length + characters;
    const unsigned capacity = XMLNodeBuilder_data.capacity;
    if (capacity < len + 1)
    {
        const unsigned cap = len * 2;
        wchar_t *dst = new wchar_t[cap];
        XMLNodeBuilder_data.capacity = cap;
        if (XMLNodeBuilder_data.buffer != 0)
        {
            memcpy(dst, XMLNodeBuilder_data.buffer, XMLNodeBuilder_data.length * sizeof(wchar_t));
            ::operator delete(XMLNodeBuilder_data.buffer);
        }
        XMLNodeBuilder_data.buffer = dst;
    }
    memcpy(XMLNodeBuilder_data.buffer + XMLNodeBuilder_data.length, text, characters * sizeof(wchar_t));
    XMLNodeBuilder_data.length += characters;
    XMLNodeBuilder_data.buffer[XMLNodeBuilder_data.length] = 0;
}

// From
// src/Resources/0x008527E0_XMLParser3000_XMLNodeBuilder_EndChildElement.cpp
// FUNCTION: 0x008527E0
bool XMLParser3000::XMLNodeBuilder::EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child,
                                                    bool *handled)
{
    *handled = true;
    return false;
}

// FUNCTION: 0x008527F0
void XMLParser3000::TextBuffer::Release()
{
    capacity = 0;
    length = 0;
    ::operator delete(buffer);
    buffer = 0;
}

// From src/Resources/0x00852820_XMLParser3000_XMLNodeBuilder_XMLNodeBuilder.cpp
// FUNCTION: 0x00852820
XMLParser3000::XMLNodeBuilder::~XMLNodeBuilder()
{
    XMLNodeBuilder_data.Release();
}

// FUNCTION: 0x00852830 XMLParser3000::XMLNodeBuilder::`scalar deleting destructor'

XMLParser3000::XMLNodeBuilder *XMLParser3000::XMLNodeBuilder::StartChildElement(const wchar_t *, Online::NameValueMap *)
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void XMLParser3000::XMLNodeBuilder::EndElement(wchar_t const *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void XMLParser3000::XMLNodeBuilder::ReadAttributes(Online::NameValueMap *)
{
}
