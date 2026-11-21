#include "../../include/XMLParser3000/XMLNodeBuilder.h"

void* __cdecl operator_new(unsigned int size);

void __cdecl operator_delete(void* p);

void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

// From src/Resources/0x00852730_XMLParser3000_XMLNodeBuilder_XMLNodeBuilder.cpp
// FUNCTION: 0x00852730
XMLParser3000::XMLNodeBuilder::XMLNodeBuilder()
{
    XMLNodeBuilder_data.unk0 = 0;
    XMLNodeBuilder_data.unk4 = 0;
    XMLNodeBuilder_data.unk8 = 0;
}

// From src/Resources/0x00852750_XMLParser3000_XMLNodeBuilder_AppendText.cpp
// FUNCTION: 0x00852750
void XMLParser3000::XMLNodeBuilder::AppendText(void* text, int count)
{
    int len = XMLNodeBuilder_data.unk4 + count;
    if ((unsigned int)XMLNodeBuilder_data.unk0 < (unsigned int)(len + 1)) {
        int cap = len * 2;
        unsigned short* dst = new unsigned short[cap];
        XMLNodeBuilder_data.unk0 = cap;
        if (XMLNodeBuilder_data.unk8 != 0) {
            memcpy(dst, XMLNodeBuilder_data.unk8, XMLNodeBuilder_data.unk4 * 2);
            operator_delete(XMLNodeBuilder_data.unk8);
        }
        XMLNodeBuilder_data.unk8 = dst;
    }
    memcpy(XMLNodeBuilder_data.unk8 + XMLNodeBuilder_data.unk4, text, count * 2);
    XMLNodeBuilder_data.unk4 += count;
    XMLNodeBuilder_data.unk8[XMLNodeBuilder_data.unk4] = 0;
}

// From src/Resources/0x008527E0_XMLParser3000_XMLNodeBuilder_EndChildElement.cpp
// FUNCTION: 0x008527E0
bool XMLParser3000::XMLNodeBuilder::EndChildElement(void* name, void* child, unsigned char* handled)
{
    *handled = 1;
    return false;
}

// From src/Resources/0x00852820_XMLParser3000_XMLNodeBuilder_XMLNodeBuilder.cpp
// FUNCTION: 0x00852820
XMLParser3000::XMLNodeBuilder::~XMLNodeBuilder()
{
    XMLNodeBuilder_data.Release();
}
