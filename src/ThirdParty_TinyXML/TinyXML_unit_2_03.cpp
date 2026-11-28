#include "../../third_party/src/tinyxml-2.5.3/tinyxml/tinyxml.h"

extern char DAT_00AEEAB0[];

// From src/ThirdParty_TinyXML/0x004B5860_FUN_004B5860.cpp
// FUNCTION: 0x004B5860
void TiXmlUnknown::Print(FILE *cfile, int depth) const
{
    if (depth > 0)
    {
        do
        {
            fprintf(cfile, DAT_00AEEAB0);
            depth = depth - 1;
        } while (depth != 0);
    }
    fprintf(cfile, "<%s>", value.c_str());
}

// From src/ThirdParty_TinyXML/0x004B5CD0_TiXmlNode_LinkEndChild.cpp
// FUNCTION: 0x004B5CD0
TiXmlNode *TiXmlNode::LinkEndChild(TiXmlNode *node)
{
    if (node->Type() == TiXmlNode::DOCUMENT)
    {
        delete node;
        if (GetDocument())
        {
            GetDocument()->SetError(TIXML_ERROR_DOCUMENT_TOP_ONLY, 0, 0, TIXML_ENCODING_UNKNOWN);
        }
        return 0;
    }
    node->parent = this;
    node->prev = lastChild;
    node->next = 0;
    if (lastChild)
    {
        lastChild->next = node;
    }
    else
    {
        firstChild = node;
    }
    lastChild = node;
    return node;
}

// From src/ThirdParty_TinyXML/0x004B61D0_TiXmlDocument_LoadFile.cpp
// FUNCTION: 0x004B61D0
bool TiXmlDocument::LoadFile(FILE *file, TiXmlEncoding encoding)
{
    if (!file)
    {
        SetError(TIXML_ERROR_OPENING_FILE, 0, 0, TIXML_ENCODING_UNKNOWN);
        return false;
    }
    Clear();
    location.Clear();
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);
    if (length <= 0)
    {
        SetError(TIXML_ERROR_DOCUMENT_EMPTY, 0, 0, TIXML_ENCODING_UNKNOWN);
        return false;
    }
    TiXmlString data;
    data.reserve(length);
    char *buf = (char *)::operator new(length + 1);
    buf[0] = 0;
    if (fread(buf, length, 1, file) != 1)
    {
        ::operator delete(buf);
        SetError(TIXML_ERROR_OPENING_FILE, 0, 0, TIXML_ENCODING_UNKNOWN);
        return false;
    }
    const char *lastPos = buf;
    const char *p = buf;
    buf[length] = 0;
    while (*p)
    {
        if (*p == 0xa)
        {
            data.append(lastPos, (p - lastPos + 1));
            p++;
            lastPos = p;
        }
        else if (*p == 0xd)
        {
            if (p - lastPos > 0)
            {
                data.append(lastPos, p - lastPos);
            }
            char nl = 0xa;
            data.append(&nl, 1);
            if (p[1] == 0xa)
            {
                p += 2;
                lastPos = p;
            }
            else
            {
                p++;
                lastPos = p;
            }
        }
        else
        {
            ++p;
        }
    }
    if (p - lastPos)
    {
        data.append(lastPos, p - lastPos);
    }
    ::operator delete(buf);
    Parse(data.c_str(), 0, encoding);
    if (error)
    {
        return false;
    }
    return true;
}

// From src/ThirdParty_TinyXML/0x004B7660_FUN_004B7660.cpp
// FUNCTION: 0x004B7660
bool TiXmlText::Blank() const
{
    for (unsigned i = 0; i < value.length(); i++)
    {
        char c = value.c_str()[i];
        if (!(isspace((unsigned char)c) || c == '\n' || c == '\r'))
            return false;
    }
    return true;
}
