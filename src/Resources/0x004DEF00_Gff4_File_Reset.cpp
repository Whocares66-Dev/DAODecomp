#include "Gff4/File.h"

// FUNCTION: 0x004DEF00
void Gff4::File::Reset()
{
    head.unk14 = 0;
    head.unk18 = 0;
    templates.Clear(false);
}
