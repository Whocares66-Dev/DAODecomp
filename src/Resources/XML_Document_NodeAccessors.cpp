#include "PCH/ResourcesPCH.h"
#include "XML_Document_Node.h"

// FUNCTION: 0x00596940
ECBase::ECString XML_Document_Node::GetName()
{
    return XML_Document_Node_data;
}

// FUNCTION: 0x00596960
ECBase::ECString XML_Document_Node::GetText()
{
    return text;
}
