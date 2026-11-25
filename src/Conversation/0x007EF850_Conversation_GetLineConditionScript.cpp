#include "Conversation.h"
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

extern unsigned short DAT_00adef14;


// FUNCTION: 0x007EF850
void* Conversation::GetLineConditionScript(unsigned int line)
{
    struct {
        Gff4::StructReader lineOut;
        int view[4];
    } tmp;
    Gff4::StructReader* reader = (Gff4::StructReader *)(GetLine(&tmp.lineOut, line));
    Gff4::Field* field = reader->GetTemplateView(tmp.view)->FindFieldById(0x2fb0);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        line = (unsigned int)&DAT_00adef14;
        void* field2 = local30.GetTemplateView(tmp.view)->FindFieldById(0x300f);
        return local30.ReadStringPtr(field2, &line);
    }
    return &DAT_00adef14;
}
