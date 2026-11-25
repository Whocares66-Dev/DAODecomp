#include "CResRef.h"
#include "CResGFF.h"
#include "CExoGFF.h"
#include "ECResMan.h"
#include "ECBase/ECString.h"
// Local declarations use the engine string family called by this translation unit.

#include "../../include/ECBase/ECString.h"

struct ResRefBuffer { char data[65]; };




namespace ECFileAccess {
namespace Aliases {
unsigned int Get();
}
}



#include <stddef.h>
namespace {
typedef CExoGFF StdLayoutClass0;
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0xB4 ? 1 : -1];
typedef char StdOffset0_unkD0[offsetof(StdLayoutClass0, unkD0) == 0xD0 ? 1 : -1];
}

// From src/Resources/0x00A38860_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A38860
CExoGFF::~CExoGFF() {
}

// From src/Resources/0x00A388F0_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A388F0
CExoGFF::CExoGFF(void* filename, unsigned short type)
 : CResGFF(type, ((ECResMan*)ECFileAccess::Aliases::Get())->GetExtensionForType((unsigned int)type).ToUpperAscii().c_str(), filename)
{
 ref68.CopyLowered(filename);
 unkD0 = 0;
}

