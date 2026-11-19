namespace std {
struct wstring {
    wstring(const char* text);
    ~wstring();
};
}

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
        ((std::wstring*)out)->std::wstring::wstring("event");
        return out;
    }
    if (type == 1) {
        ((std::wstring*)out)->std::wstring::wstring("location");
        return out;
    }
    if (type == 2) {
        ((std::wstring*)out)->std::wstring::wstring("command");
        return out;
    }
    if (type == 3) {
        ((std::wstring*)out)->std::wstring::wstring("effect");
        return out;
    }
    if (type == 4) {
        ((std::wstring*)out)->std::wstring::wstring("itemproperty");
        return out;
    }
    if (type == 5) {
        ((std::wstring*)out)->std::wstring::wstring("player");
        return out;
    }
    ((std::wstring*)out)->std::wstring::wstring("");
    return out;
}
