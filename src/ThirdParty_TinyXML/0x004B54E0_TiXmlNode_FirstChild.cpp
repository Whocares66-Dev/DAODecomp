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
    TiXmlNode *FirstChild(const char *value);
};

// FUNCTION: 0x004B54E0
TiXmlNode *TiXmlNode::FirstChild(const char *value)
{
    TiXmlNode *node = firstChild;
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
