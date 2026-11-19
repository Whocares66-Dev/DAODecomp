#include <stdio.h>

void FUN_008C1A60(FILE* f, const char* s);

namespace NXU {

class TiXmlNode {
public:
    virtual ~TiXmlNode();
    virtual void Print(FILE* cfile, int depth);
    char pad0[0x28 - 4];
    TiXmlNode* nextSibling;
};

class TiXmlDocument {
public:
    void Print(FILE* cfile, int depth);
    char pad0[0x18];
    TiXmlNode* firstChild;
};

}

// FUNCTION: 0x008D6010
void NXU::TiXmlDocument::Print(FILE* cfile, int depth)
{
    for (NXU::TiXmlNode* n = this->firstChild; n != 0; n = n->nextSibling) {
        n->Print(cfile, depth);
        FUN_008C1A60(cfile, "\n");
    }
}
