#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    int GetLineConditionScriptParameter(unsigned int line);
};

// FUNCTION: 0x007EF8E0
int Conversation::GetLineConditionScriptParameter(unsigned int line)
{
    Gff4::StructReader local20;
    Gff4::StructReader* reader = GetLine(&local20, line);
    Gff4::Field* field;
    {
        Gff4::StructReader local10;
        field = reader->GetTemplateView(&local10)->FindFieldById(0x2fb0);
    }
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        line = 0;
        Gff4::StructReader local10b;
        Gff4::Field* field2 = local30.GetTemplateView(&local10b)->FindFieldById(0x3010);
        return local30.ReadDword((unsigned int*)field2, &line);
    }
    return 0;
}
