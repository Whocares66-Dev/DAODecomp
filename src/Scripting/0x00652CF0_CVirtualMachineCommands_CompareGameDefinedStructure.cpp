class CScriptEvent {
public:
    int Equals(const void* other);
};

class CScriptLocation {
public:
    bool Equals(const CScriptLocation* other) const;
};

class Command {
public:
    int operator==(const Command& other) const;
};

class CVirtualMachineCommands {
public:
    virtual ~CVirtualMachineCommands();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int index, int arg);
    virtual void ReportMessage(void* text);
    virtual void ReportError(void* scriptName, int error);
    int selfValid;
    unsigned int selfId;
    void** commandTable;
    int CompareGameDefinedStructure(int type, void* a, void* b);
};

// FUNCTION: 0x00652CF0
int CVirtualMachineCommands::CompareGameDefinedStructure(int type, void* a, void* b)
{
    if (a != 0 && b != 0) {
        if (type == 0) {
            return ((CScriptEvent*)a)->Equals(b);
        }
        if (type == 1) {
            return ((CScriptLocation*)a)->Equals((const CScriptLocation*)b);
        }
        if (type == 2) {
            return ((Command*)a)->operator==(*(const Command*)b);
        }
        if (type == 3) {
            return *(int*)((char*)a + 0x20) == *(int*)((char*)b + 0x20);
        }
        if (type == 4) {
            return *(int*)((char*)a + 0x20) == *(int*)((char*)b + 0x20);
        }
        if (type == 5) {
            return a == b;
        }
    }
    return 0;
}
