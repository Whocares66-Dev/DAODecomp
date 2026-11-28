#include <stdio.h>

class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void Print(FILE *cfile, int depth) const;
    char pad0[0x28 - 4];
    TiXmlNode *nextSibling;
};

class TiXmlDocument
{
  public:
    void Print(FILE *cfile, int depth) const;
    char pad0[0x18];
    TiXmlNode *firstChild;
};

// Prints each child of the document followed by a newline.
// FUNCTION: 0x004B5710
void TiXmlDocument::Print(FILE *cfile, int depth) const
{
    for (const TiXmlNode *node = firstChild; node; node = node->nextSibling)
    {
        node->Print(cfile, depth);
        fprintf(cfile, "\n");
    }
}
