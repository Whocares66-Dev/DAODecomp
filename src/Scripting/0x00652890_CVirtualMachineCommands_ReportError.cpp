#include "ECBase/ECString.h"
// Candidate for 0x00652890 CVirtualMachineCommands::ReportError.



class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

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
};

// FUNCTION: 0x00652890
void CVirtualMachineCommands::ReportError(void* scriptName, int error)
{
    ECBase::ECString unused;
    ECBase::ECString name;
    int obj = g_clientExoApp->GetObjectById(selfId);
    if (obj != 0) {
        name = *(ECBase::ECString*)(obj + 0xb8);
    }
}
