// Candidate for 0x008D6190 NXU::TiXmlUnknown::Print.
#include <stdio.h>

extern char DAT_00AEEAB0[];

int fprintf(void *f, const char *fmt, ...);

namespace NXU
{
class TiXmlUnknown
{
  public:
    char pad0[0x20];
    char *unk20;
    void Print(FILE *cfile, int depth) const;
};
} // namespace NXU

// FUNCTION: 0x004B5860
void NXU::TiXmlUnknown::Print(FILE *cfile, int depth) const
{
    if (depth > 0)
    {
        do
        {
            fprintf(cfile, DAT_00AEEAB0);
            depth = depth - 1;
        } while (depth != 0);
    }
    fprintf(cfile, "<%s>", this->unk20 + 8);
}
