#include <string.h>

class TiXmlNode
{
  public:
    virtual ~TiXmlNode()
    {
    }
    int unk4[3];
    TiXmlNode *parent;
    int unk14;
    TiXmlNode *firstChild;
    TiXmlNode *lastChild;
    char *valueRep;
    TiXmlNode *prev;
    TiXmlNode *next;
    TiXmlNode *NextSibling(const char *value);
};

// Finds the next sibling whose value matches the supplied string.
// FUNCTION: 0x004B5530
TiXmlNode *TiXmlNode::NextSibling(const char *value)
{
    TiXmlNode *node = next;
    while (node)
    {
        if (strcmp(node->valueRep + 8, value) == 0)
        {
            return node;
        }
        node = node->next;
    }
    return 0;
}
