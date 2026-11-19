namespace Stub {
bool ReturnFalse();
}

namespace EngineServices {
void* Get();
void* GetLog();
}

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

class DADM {
public:
    void CloseHeartBeatSocket();
    void ShutdownHeartBeat();
    int pad0[0x1c / 4];
    int unk1C;
};

// FUNCTION: 0x004A4BF0
void DADM::ShutdownHeartBeat()
{
    if (unk1C == 2) {
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\DADM.cpp", 0x35e, 0xe, L"Received DADM HeartBeat!");
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\DADM.cpp", 0x35f, 0xe, L"Shutting Down DADM HeartBeat!");
        CloseHeartBeatSocket();
        unk1C = 3;
    }
}
