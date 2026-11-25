#include "Conversation.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
extern unsigned short DAT_00adef14;


// FUNCTION: 0x007EFEF0
void* Conversation::GetLineActiveKeyTag(unsigned int line, unsigned int index)
{
    void* defaultValue = &DAT_00adef14;
    int local40[4];
    int local30[4];
    int local50[4];
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = (Gff4::StructReader *)(GetLine(local40, line));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local30))->FindFieldById(0x30d4);
    reader->ReadList(local50, field);
    // Expose the header method's hidden result buffer to retain its returned pointer.
    typedef Gff4::StructReader* (Gff4::ListReader::*GetStructElementOut)(void*, unsigned int);
    Gff4::StructReader* elem = (reinterpret_cast<Gff4::ListReader*>(local50)->*reinterpret_cast<GetStructElementOut>(&Gff4::ListReader::GetStructElement))(local20, index);
    void* field2 = ((Gff4::TemplateView*)elem->GetTemplateView(local10))->FindFieldById(0x2f46);
    return elem->ReadStringPtr(field2, &defaultValue);
}


