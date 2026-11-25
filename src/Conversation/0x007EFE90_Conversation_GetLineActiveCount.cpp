#include "Conversation.h"
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


}


// FUNCTION: 0x007EFE90
unsigned int Conversation::GetLineActiveCount(unsigned int line)
{
    int local20[4];
    int local10[4];
    void* list[4];
    Gff4::StructReader* reader = (Gff4::StructReader *)(GetLine(local20, line));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x30d4);
    reader->ReadList(list, field);
    if (list[0] != 0) {
        return *(unsigned int*)list[0];
    }
    return 0;
}
