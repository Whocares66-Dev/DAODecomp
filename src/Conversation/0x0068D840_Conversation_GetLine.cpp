#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// StructReader.h embeds a second ImageView layout under the same name.
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
namespace Gff4 {
class GenericRef {
public:
    void GetStructReader(void* out);
};
}

class Conversation {
public:
    void * GetLine(void* out, unsigned int index);
};

// FUNCTION: 0x0068D840
void * Conversation::GetLine(void* out, unsigned int index)
{
    Gff4::StructReader root;
    int buf[3];
    reinterpret_cast<Gff4::ImageView*>(this)->GetRootStructReader(&root);
    int* list = (int*)root.GetListPtrById(buf, 0x2ee2);
    int ref[4];
    int ref2[4] = { list[1], list[2], 0, 0 };
    char* item = (char*)list[0] + index * 8;
    int v = *(int*)(item + 8);
    ref[0] = ref2[0];
    ref[3] = *(unsigned short*)(item + 4);
    ref[2] = v;
    ref[1] = ref2[1];
    reinterpret_cast<Gff4::GenericRef*>(&ref[0])->GetStructReader(out);
    return out;
}
