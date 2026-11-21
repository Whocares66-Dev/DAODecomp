// Candidate for 0x007EFC30 Conversation::LineHasCut

#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

}

class Conversation {
public:
    char pad0[0x1C];
    int resourceHandle;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    bool LineHasCut(int line);
};

// FUNCTION: 0x007EFC30
bool Conversation::LineHasCut(int line)
{
    int local20[4];
    int local10[4];
    void* v = GetLine(local10, line)->GetValueRefById(local20, 0x2fb3);
    return *(int*)((char*)v + 8) != -1;
}
