// Candidate for 0x00A3D580 ScriptDebugger::FindNextVariableInScope.

class ScriptDebugger {
public:
    int FindNextVariableInScope(int file, int offset, int minStackOffset);
private:
    char pad0[0x3c];
    int* starts;
    int* ends;
    int unk44[3];
    int count;
    int* unk54;
    int* unk58;
    int* unk5c;
};

// FUNCTION: 0x00A3D580
int ScriptDebugger::FindNextVariableInScope(int file, int offset, int minStackOffset)
{
    int bestIdx = -1;
    int bestVal = 0x7fffffff;
    int i = 0;
    int result = -1;
    if (count > 0) {
        int* p = unk54;
        int diff = (int)unk58 - (int)unk54;
        do {
            result = *(int*)((char*)p + diff);
            bool inScope = false;
            if (result != -1) {
                if (offset >= *p && offset <= result) {
                    inScope = true;
                }
            } else if (*p >= starts[file] && *p < ends[file]) {
                inScope = true;
            }
            if (inScope) {
                int v = unk5c[i];
                if (v > minStackOffset && bestVal > v) {
                    bestVal = v;
                    bestIdx = i;
                }
            }
            ++i;
            ++p;
            result = bestIdx;
        } while (i < count);
    }
    return result;
}
