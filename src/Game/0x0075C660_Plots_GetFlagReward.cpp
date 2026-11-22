#include "Gff4/StructReader.h"

class Plots
{
public:
    void FindFlagStruct(Gff4::StructReader* out, unsigned int plotIndex, int flagId);
    int GetFlagReward(unsigned int plotIndex, int flagId);
};

// FUNCTION: 0x0075C660
int Plots::GetFlagReward(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    int buf[4];
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        flagId = 0;
        Gff4::Field* field = local.GetTemplateView(buf)->FindFieldById(0x32cb);
        return local.ReadDword(reinterpret_cast<unsigned int*>(field), reinterpret_cast<unsigned int*>(&flagId));
    }
    return 0;
}
