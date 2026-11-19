// Candidate for 0x00A3D620 ScriptDebugger::FindFunctionVariable.

extern short DAT_00B58D3C;

struct ScriptVarEntry {
    char pad[28];
    bool MatchName(const short* s);
};

class ScriptDebugger {
public:
    int FindFunctionVariable(int file, int n);
private:
    char pad0[0x3c];
    int* unk3C;
    int* unk40;
    int* unk44;
    ScriptVarEntry* unk48;
    int unk4C;
    int unk50;
    int* unk54;
};

// FUNCTION: 0x00A3D620
int ScriptDebugger::FindFunctionVariable(int file, int n)
{
    int result = unk44[file] - n;
    if (unk48[file].MatchName(&DAT_00B58D3C)) {
        result = result + 1;
    }
    int target = unk3C[file];
    int count = unk50;
    int i = 0;
    if (count > 0) {
        int* p = unk54;
        do {
            if (*p == target) {
                result = result - 1;
                if (result == 0) {
                    return i;
                }
            }
            ++i;
            ++p;
        } while (i < count);
    }
    return -1;
}
