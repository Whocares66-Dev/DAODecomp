#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


struct Ref {
    unsigned int file;
    unsigned int index;
    unsigned int label;
};

class File {
public:
    void* GetTemplateViewRef(void* out, unsigned int index);
    char pad0[0x30];
    unsigned int rootRef;
    Ref GetRootRef();
};
}

// FUNCTION: 0x004DAAA0
Gff4::Ref Gff4::File::GetRootRef()
{
    int buf[4];
    GetTemplateViewRef(buf, 0);
    unsigned int label = ((TemplateView*)buf)->GetLabel();
    Ref r;
    r.file = rootRef;
    r.index = 0;
    r.label = label;
    return r;
}
