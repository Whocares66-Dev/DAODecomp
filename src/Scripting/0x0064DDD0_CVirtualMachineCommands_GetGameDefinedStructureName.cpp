#include "ECBase/ECString.h"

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
    void* GetGameDefinedStructureName(void* out, int type);
};

// FUNCTION: 0x0064DDD0
void* CVirtualMachineCommands::GetGameDefinedStructureName(void* out, int type)
{
    volatile int tmp = 0;
    if (type == 0) {
        ((ECBase::ECString*)out)->ECBase::ECString::ECString("event");
        return out;
    }
    if (type == 1) {
        ((ECBase::ECString*)out)->ECBase::ECString::ECString("location");
        return out;
    }
    if (type == 2) {
        ((ECBase::ECString*)out)->ECBase::ECString::ECString("command");
        return out;
    }
    if (type == 3) {
        ((ECBase::ECString*)out)->ECBase::ECString::ECString("effect");
        return out;
    }
    if (type == 4) {
        ((ECBase::ECString*)out)->ECBase::ECString::ECString("itemproperty");
        return out;
    }
    if (type == 5) {
        ((ECBase::ECString*)out)->ECBase::ECString::ECString("player");
        return out;
    }
    ((ECBase::ECString*)out)->ECBase::ECString::ECString("");
    return out;
}
