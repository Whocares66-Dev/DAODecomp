// Candidate for 0x00652890 CVirtualMachineCommands::ReportError.

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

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
    std::wstring unused;
    std::wstring name;
    int obj = g_clientExoApp->GetObjectById(selfId);
    if (obj != 0) {
        name = *(std::wstring*)(obj + 0xb8);
    }
}
