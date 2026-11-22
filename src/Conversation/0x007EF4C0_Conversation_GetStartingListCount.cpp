#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#define TemplateView StructReaderTemplateView
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef TemplateView

class Conversation {
public:
    unsigned int GetStartingListCount();
};

// FUNCTION: 0x007EF4C0
unsigned int Conversation::GetStartingListCount()
{
    int list[2];
    Gff4::StructReader root;
    int tmp[4];
    reinterpret_cast<Gff4::ImageView*>(this)->GetRootStructReader(&root);
    void* field = ((Gff4::TemplateView*)root.GetTemplateView(tmp))->FindFieldById(0x2ee0);
    root.MakeListReader(list, field);
    if (list[0] != 0 && list[1] != -1)
    {
        return *(unsigned int*)(list[1] + list[0]);
    }
    return 0;
}
