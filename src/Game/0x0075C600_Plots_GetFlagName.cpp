#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
namespace Gff4 {



}

extern int DAT_00ADEF14;

class Plots
{
public:
    void FindFlagStruct(Gff4::StructReader* out, unsigned int plotIndex, int flagId);
    const wchar_t* GetFlagName(unsigned int plotIndex, int flagId);
};

// FUNCTION: 0x0075C600
const wchar_t* Plots::GetFlagName(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    int buf[4];
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        flagId = (int)&DAT_00ADEF14;
        void* field = local.GetTemplateView(buf)->FindFieldById(0x32ca);
        return (const wchar_t*)local.ReadStringPtr(field, &flagId);
    }
    return (const wchar_t*)&DAT_00ADEF14;
}
