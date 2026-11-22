#include "../../include/CExoGFF.h"

namespace ECFileAccess {
struct Aliases { static unsigned int Get(); };
}

class String : public std::wstring { public: std::wstring ToUpperAscii(); };

class ECResMan { public: String GetExtensionForType(const unsigned int&); };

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
 resRef.CopyLowered(filename);
 unkD0 = 0;
}

