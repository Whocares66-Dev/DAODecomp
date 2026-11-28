#include <string.h>
#include "TiXml.h"

// NXU's own TinyXML copy has the layout of the engine's (see include/TiXml.h):
// node links at +0x10..+0x28, the tag in a TiXmlString at +0x20, the attribute
// set at +0x2C.

// Depth-first search below root for an element called name (case-insensitive);
// with attr, the element's first attribute must also have that value. Its
// register convention (root in edi, attr in ebx) exists only because
// getElementText, its caller, is in the same unit.
// FUNCTION: 0x008B66E0
static TiXmlNode *getElement(TiXmlNode *root, const char *name, const char *attr)
{
    if (name == 0)
        return 0;
    TiXmlNode *found = 0;
    TiXmlNode *n = root->firstChild;
    while (n != 0)
    {
        if (n->type == 1 && _stricmp(n->Value(), name) == 0)
        {
            if (attr == 0)
            {
                found = n;
                break;
            }
            NXU::TiXmlAttribute *an = n->ToElement()->FirstAttribute();
            if (an != 0)
            {
                const char *s = an->value.data();
                if (_stricmp(s, attr) == 0)
                {
                    found = n;
                    break;
                }
            }
        }
        while (n->next == 0)
        {
            if (n == root)
                goto done;
            n = n->parent;
        }
        if (n == root)
            break;
        n = n->next;
    }
done:
    return found;
}

// Text of the first child of the element called name below root (0 unless that
// child is text); *found says whether the element exists. Not the function
// under test: it is here so getElement gets its convention.
const char *getElementText(TiXmlNode *root, const char *name, bool *found)
{
    TiXmlNode *e = getElement(root, name, 0);
    if (!e)
    {
        *found = false;
        return 0;
    }
    *found = true;
    TiXmlNode *c = e->firstChild;
    if (c && c->type == 4)
        return c->Value();
    return 0;
}
