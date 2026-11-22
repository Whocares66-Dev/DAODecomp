#include "ScriptVariableNames.h"
// Returns the indexed entry from the supplied vector or the singleton, with a default for out-of-range indices.
// FUNCTION: 0x004C08D0
ScriptVariableNames::Entry* FUN_004C08D0(std::vector<ScriptVariableNames::Entry*>* v, unsigned i) {
    if (v) return v->Get(i);
    return ScriptVariableNames::s_instance.entries.Get(i);
}
