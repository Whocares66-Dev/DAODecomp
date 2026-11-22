#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// StructReader.h embeds a partial ImageView declaration with the same layout.
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView

class Conversation {
public:
    char pad0[0x20];
    int GetLineCount();
};

// FUNCTION: 0x007F0010
int Conversation::GetLineCount()
{
    Gff4::StructReader root;
    int tmp[3];
    reinterpret_cast<Gff4::ImageView*>(reinterpret_cast<char*>(this) + 0x20)->GetRootStructReader(&root);
    int* p = (int*)root.GetListPtrById(tmp, 0x2ee2);
    if (*p != 0) {
        return *(int*)*p;
    }
    return 0;
}
