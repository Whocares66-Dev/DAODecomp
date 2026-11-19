class ScriptOwner;

class ScriptDebugger {
public:
    int FindFunction(int offset);
private:
    ScriptOwner* owner;
    int unk04;
    void* buf08;
    int unk0C;
    void* buf10;
    int unk14[8];
    int funcCount;
    int unk38;
    int* starts;
    int* ends;
};

// FUNCTION: 0x00A3D490
int ScriptDebugger::FindFunction(int offset)
{
    for (int i = 0; i < funcCount; ++i) {
        if (!(offset < starts[i]) && offset < ends[i]) {
            return i;
        }
    }
    return -1;
}
