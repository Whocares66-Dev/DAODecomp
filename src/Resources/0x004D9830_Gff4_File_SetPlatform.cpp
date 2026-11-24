#include "Gff4/File.h"  // verified class header (tools/adopt.py)
class Stub {
public:
    int SetDword_0x8(int);
};

namespace Gff4 {

}
// FUNCTION: 0x004D9830
int Gff4::File::SetPlatform(int a0)
{
    return ((Stub*)this)->SetDword_0x8(a0);
}
