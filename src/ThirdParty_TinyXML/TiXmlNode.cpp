#include "TiXml.h"

#include <string.h>

// From src/ThirdParty_TinyXML/0x004B54E0_TiXmlNode_FirstChild.cpp
// FUNCTION: 0x004B54E0
TiXmlNode *TiXmlNode::FirstChild(const char *value)
{
    TiXmlNode *node = firstChild;
    while (node)
    {
        if (strcmp(node->Value(), value) == 0)
        {
            return node;
        }
        node = node->next;
    }
    return 0;
}

class TiXmlElement;

// From src/ThirdParty_TinyXML/0x004B5580_TiXmlNode_FirstChildElement.cpp
// FUNCTION: 0x004B5580
TiXmlElement *TiXmlNode::FirstChildElement()
{
    TiXmlNode *node = firstChild;
    while (node)
    {
        if (node->ToElement())
        {
            return node->ToElement();
        }
        node = node->next;
    }
    return 0;
}
