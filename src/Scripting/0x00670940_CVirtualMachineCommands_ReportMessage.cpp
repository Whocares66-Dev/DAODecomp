namespace std {
struct wstring {
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    bool operator!=(const std::wstring& other);
};
}

class AIMaster {
public:
    void AppendCommaText(void* text);
};

class CClientExoApp {
public:
    int pad0[0x1ac / 4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachineCommands {
public:
    int pad0[3];
    void** commandTable;
    void ReportMessage(void* text);
};

// FUNCTION: 0x00670940
void CVirtualMachineCommands::ReportMessage(void* text)
{
    AIMaster* master = g_clientExoApp->aiMaster;
    bool differs;
    {
        std::wstring empty("");
        differs = ((ECBase::ECString*)text)->operator!=(empty);
    }
    if (differs) {
        master->AppendCommaText(text);
    }
}
