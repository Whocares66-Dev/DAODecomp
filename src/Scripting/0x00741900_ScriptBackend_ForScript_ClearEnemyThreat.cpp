// Candidate for 0x00741900 ScriptBackend::ForScript_ClearEnemyThreat.

class ThreatTable {
public:
    int FindEntryIndex(unsigned int objectId);
    void RemoveAt(unsigned int index);
};

class ScriptBackend {
public:
    ThreatTable threatTable;
    void ForScript_ClearEnemyThreat(unsigned int objectId);
};

// FUNCTION: 0x00741900
void ScriptBackend::ForScript_ClearEnemyThreat(unsigned int objectId)
{
    unsigned int index = threatTable.FindEntryIndex(objectId);
    if (index != 0xffffffff) {
        threatTable.RemoveAt(index);
    }
}
