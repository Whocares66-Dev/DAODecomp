#include "ECBase/ECString.h"


namespace ECFileAccess {
bool FindFiles(void* a, const ECBase::ECString& pattern, void* b, void* c);
bool FindAllFiles(void* a, void* b, void* c);
}

// FUNCTION: 0x004C9A90
bool ECFileAccess::FindAllFiles(void* a, void* b, void* c) {
    return FindFiles(a, ECBase::ECString(L"*"), b, c);
}
