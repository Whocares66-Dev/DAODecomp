#include "../../third_party/src/tinyxml-2.5.3/tinyxml/tinystr.h"

// Reserves space for the string while preserving its contents.
// From src/ThirdParty_TinyXML/0x004B5140_FUN_004B5140.cpp
// FUNCTION: 0x004B5140
void TiXmlString::reserve(size_t cap)
{
    if (cap > capacity())
    {
        TiXmlString tmp;
        tmp.init(size(), cap);
        memcpy(tmp.start(), start(), size());
        Rep *p = rep_;
        rep_ = tmp.rep_;
        tmp.rep_ = p;
    }
}

#include "../../third_party/src/tinyxml-2.5.3/tinyxml/tinyxml.h"
#include <string.h>
#pragma intrinsic(strlen)

// From src/ThirdParty_TinyXML/0x004B5410_TiXmlNode_CopyTo.cpp
// FUNCTION: 0x004B5410
void TiXmlNode::CopyTo(TiXmlNode *target) const
{
    const char *p = value.c_str();
    target->value.assign(p, (unsigned)strlen(p));
    target->userData = userData;
}

#include <stdlib.h>

// From src/ThirdParty_TinyXML/0x004B5450_TiXmlNode_Clear.cpp
// FUNCTION: 0x004B5450
void TiXmlNode::Clear()
{
    TiXmlNode *node = firstChild;
    if (node)
    {
        do
        {
            TiXmlNode *old = node;
            node = node->next;
            delete old;
        } while (node);
    }
    firstChild = 0;
    lastChild = 0;
}

// From src/ThirdParty_TinyXML/0x004B5480_TiXmlNode_RemoveChild.cpp
// FUNCTION: 0x004B5480
bool TiXmlNode::RemoveChild(TiXmlNode *removeThis)
{
    if (removeThis->parent != this)
    {
        return false;
    }
    if (removeThis->next)
    {
        removeThis->next->prev = removeThis->prev;
    }
    else
    {
        lastChild = removeThis->prev;
    }
    if (removeThis->prev)
    {
        removeThis->prev->next = removeThis->next;
    }
    else
    {
        firstChild = removeThis->next;
    }
    delete removeThis;
    return true;
}

// Finds the next sibling whose value matches the supplied string.
// From src/ThirdParty_TinyXML/0x004B5530_FUN_004B5530.cpp
// FUNCTION: 0x004B5530
const TiXmlNode *TiXmlNode::NextSibling(const char *value) const
{
    const TiXmlNode *node = next;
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

// From src/ThirdParty_TinyXML/0x004B55B0_TiXmlNode_FirstChildElement.cpp
// FUNCTION: 0x004B55B0
const TiXmlElement *TiXmlNode::FirstChildElement(const char *value) const
{
    const TiXmlNode *node;
    for (node = FirstChild(value); node; node = node->NextSibling(value))
    {
        if (node->ToElement())
            return node->ToElement();
    }
    return 0;
}

// From src/ThirdParty_TinyXML/0x004B55F0_TiXmlNode_NextSiblingElement.cpp
// FUNCTION: 0x004B55F0
const TiXmlElement *TiXmlNode::NextSiblingElement(const char *value) const
{
    const TiXmlNode *node = NextSibling(value);
    while (node)
    {
        if (node->ToElement())
            return node->ToElement();
        node = node->NextSibling(value);
    }
    return 0;
}

// Prints each child of the document followed by a newline.
// From src/ThirdParty_TinyXML/0x004B5710_FUN_004B5710.cpp
// FUNCTION: 0x004B5710
void TiXmlDocument::Print(FILE *cfile, int depth) const
{
    for (const TiXmlNode *node = firstChild; node; node = node->NextSibling())
    {
        node->Print(cfile, depth);
        fprintf(cfile, "\n");
    }
}

// From src/ThirdParty_TinyXML/0x004B57A0_FUN_004B57A0.cpp
// FUNCTION: 0x004B57A0
void TiXmlComment::Print(FILE *cfile, int depth) const
{
    if (depth > 0)
    {
        do
        {
            fprintf(cfile, "    ");
            depth = depth - 1;
        } while (depth != 0);
    }
    fprintf(cfile, "<!--%s-->", value.c_str());
}

// From src/ThirdParty_TinyXML/0x004B5800_FUN_004B5800.cpp
// FUNCTION: 0x004B5800
void TiXmlText::CopyTo(TiXmlText *target) const
{
    TiXmlNode::CopyTo(target);
    target->cdata = cdata;
}

// From src/ThirdParty_TinyXML/0x004B5DA0_TiXmlElement_Attribute.cpp
// FUNCTION: 0x004B5DA0
const char *TiXmlElement::Attribute(const char *name, int *value) const
{
    const char *string = Attribute(name);
    if (value)
    {
        if (string)
        {
            *value = atoi(string);
            return string;
        }
        *value = 0;
    }
    return string;
}

// Prints an XML element, its attributes, and children.
// From src/ThirdParty_TinyXML/0x004B5ED0_FUN_004B5ED0.cpp
// FUNCTION: 0x004B5ED0
void TiXmlElement::Print(FILE *cfile, int depth) const
{
    int i;
    for (i = 0; i < depth; i++)
        fprintf(cfile, "    ");
    fprintf(cfile, "<%s", value.c_str());
    const TiXmlAttribute *attrib = attributeSet.First();
    for (; attrib; attrib = attrib->Next())
    {
        fprintf(cfile, " ");
        attrib->Print(cfile, depth);
    }
    if (!firstChild)
        fprintf(cfile, " />");
    else if (firstChild == lastChild && firstChild->ToText())
    {
        fprintf(cfile, ">");
        firstChild->Print(cfile, depth + 1);
        fprintf(cfile, "</%s>", value.c_str());
    }
    else
    {
        fprintf(cfile, ">");
        for (TiXmlNode *node = firstChild; node; node = node->NextSibling())
        {
            if (!node->ToText())
                fprintf(cfile, "\n");
            node->Print(cfile, depth + 1);
        }
        fprintf(cfile, "\n");
        for (i = 0; i < depth; ++i)
            fprintf(cfile, "    ");
        fprintf(cfile, "</%s>", value.c_str());
    }
}

// Prints text as CDATA or as an encoded XML string.
// From src/ThirdParty_TinyXML/0x004B66B0_FUN_004B66B0.cpp
// FUNCTION: 0x004B66B0
void TiXmlText::Print(FILE *cfile, int depth) const
{
    if (cdata)
    {
        fprintf(cfile, "\n");
        for (int i = 0; i < depth; ++i)
            fprintf(cfile, "    ");
        fprintf(cfile, "<![CDATA[%s]]>\n", value.c_str());
    }
    else
    {
        TiXmlString buffer;
        EncodeString(value, &buffer);
        fprintf(cfile, "%s", buffer.c_str());
    }
}
