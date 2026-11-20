namespace std {
struct wstring {
    wstring();
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
    void append(const void* right);
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } storage;
    int size;
    unsigned int capacity;
};
}

struct Stub {
    static bool ReturnFalse();
};

struct EngineServices {
    static void* Get();
    static void* GetLog();
};

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

class CClientVirtualMachineCommands {
public:
    void LogScriptOutput(void* message, int logChannel);
    int pad[3];
    void** commandTable;
};

// FUNCTION: 0x006D9900
void CClientVirtualMachineCommands::LogScriptOutput(void* message, int logChannel)
{
    std::wstring text;
    text = "Client Script Output \t";
    text.append(message);
    Stub::ReturnFalse();
    if (EngineServices::Get() != 0) {
        const wchar_t* s = text.storage.ptr;
        if (text.capacity < 8)
            s = text.storage.buf;
        ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\cvirtualmachinecommands.cpp", 0x55c, 0x13, L"%ls", s);
    }
}
