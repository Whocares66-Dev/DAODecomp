namespace std {
class wstring {
public:
    int pad0;
    char buf[16];
    unsigned int size;
    unsigned int res;
    wstring() {}
    ~wstring();
    const wchar_t* c_str() const { return res >= 8 ? *(wchar_t* const*)buf : (const wchar_t*)buf; }
};
}

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

class EngineServices {
public:
    static void* Get();
    static void* GetLog();
};

class Stub {
public:
    static bool ReturnFalse();
};

class OnlineFeatures {
public:
    void LogError(int code, int arg1, int arg2);
private:
    std::wstring GetFeslErrorText(int code, int count, void* entries);
};

// FUNCTION: 0x00479010
void OnlineFeatures::LogError(int code, int arg1, int arg2)
{
    std::wstring text = GetFeslErrorText(code, arg1, (void*)arg2);
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get() != 0) {
            ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0xeb1, 0x2e, L"Plasma: %s", text.c_str());
        }
    }
}
