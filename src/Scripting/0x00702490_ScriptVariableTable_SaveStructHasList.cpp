// Candidate for 0x00702490 ScriptVariableTable::SaveStructHasList. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class BlockRef {
public:
    bool HasField(unsigned int id);
};
}

class ScriptVariableTable {
public:
    static bool SaveStructHasList(void* saveStruct);
};

// FUNCTION: 0x00702490
bool ScriptVariableTable::SaveStructHasList(void* saveStruct)
{
    return reinterpret_cast<Gff4::BlockRef*>(saveStruct)->HasField(17000);
}
