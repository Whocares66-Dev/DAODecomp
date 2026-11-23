#include <string>
namespace std {
template<> wstring::~basic_string();
}
#include "Gff4/StructReader.h"
// StructReader.h supplies the 0x1c-byte std::wstring declaration.
#define STDWSTRING_H
#include <LocString.h>

class Plots
{
public:
    void FindFlagStruct(Gff4::StructReader* out, unsigned int plotIndex, int flagId);
    LocString* GetFlagJournalText(LocString* out, unsigned int plotIndex, int flagId);
};

// FUNCTION: 0x0075C720
LocString* Plots::GetFlagJournalText(LocString* out, unsigned int plotIndex, int flagId)
{
    Gff4::StructReader reader;
    volatile int zero = 0;
    FindFlagStruct(&reader, plotIndex, flagId);
    if (reader.dataPtr != 0)
    {
        reader.GetLocalisedString(out, 0x32cc, &static_cast<const LocString&>(LocString()));
        return out;
    }
    out->LocString::LocString();
    return out;
}
