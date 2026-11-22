#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

class Conversation {
public:
    char pad0[0x20];
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    int GetLineActionScriptParameter(unsigned int line);
};

// FUNCTION: 0x007EFBA0
int Conversation::GetLineActionScriptParameter(unsigned int line)
{
    int locals[8];
    Gff4::StructReader* reader = GetLine(&locals[0], line);
    Gff4::Field* field = reader->GetTemplateView(&locals[4])->FindFieldById(0x2fb1);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        line = 0;
        Gff4::Field* field2 = local30.GetTemplateView(&locals[4])->FindFieldById(0x3010);
        return local30.ReadDword((unsigned int*)field2, &line);
    }
    return 0;
}
