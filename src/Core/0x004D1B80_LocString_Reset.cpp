#include "LocString.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}


// FUNCTION: 0x004D1B80
void LocString::Reset()
{
    unk04 = -1;
    text.Assign(L"");
    unk0 = 0;
    b24 = 0;
    b25 = 0;
    b26 = 0;
}
