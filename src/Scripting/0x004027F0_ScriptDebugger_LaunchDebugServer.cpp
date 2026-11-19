namespace std {
    class wstring {
    public:
        char pad[28];
        wstring();
        wstring(const wchar_t* s);
        ~wstring();
    };
}

class EngineServices {
public:
    static EngineServices* Get();
    void LaunchProcess(std::wstring* path, std::wstring* args, bool wait);
};

class ScriptDebugger {
public:
    static bool LaunchDebugServer();
};

// FUNCTION: 0x004027F0
bool ScriptDebugger::LaunchDebugServer()
{
    std::wstring args;
    std::wstring path(L"utils/DebugServer.exe");
    EngineServices::Get()->LaunchProcess(&path, &args, false);
    return true;
}
