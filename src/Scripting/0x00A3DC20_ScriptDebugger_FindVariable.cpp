namespace ECBase {
    class ECString {
    public:
        bool operator==(void* other);
    };
}

class ScriptDebugger {
public:
    int FindVariable(void* name, void* type, int stackSlot);
private:
    char pad0[0x7c];
    int count;
    int* flagsA;
    int unk84;
    int* unk88;
    int* slots;
    char* names;
    char* types;
};

// FUNCTION: 0x00A3DC20
int ScriptDebugger::FindVariable(void* name, void* type, int stackSlot)
{
    int i = 0;
    if (count > 0) {
        int off = 0;
        do {
            if (flagsA[i] == 0) {
                bool m = ((ECBase::ECString*)(names + off))->operator==(name);
                if (m) {
                    m = ((ECBase::ECString*)(types + off))->operator==(type);
                    if (m && slots[i] == stackSlot) {
                        return i;
                    }
                }
            }
            i = i + 1;
            off = off + 0x1c;
        } while (i < count);
    }
    return -1;
}
