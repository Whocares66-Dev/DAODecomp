#include "RIMTreeManager.h"

// FUNCTION: 0x00A58510
ECBase::ECString RIMTree::MakeRimFileName(const ECBase::ECString& name) {
    ECBase::ECString result(name);
    if (!result.empty()) {
        result.append(L".rim");
    }
    return result;
}

