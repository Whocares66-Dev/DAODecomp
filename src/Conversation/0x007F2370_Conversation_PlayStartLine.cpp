namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
    const wchar_t* c_str() const {
        return *(const unsigned int*)((const char*)this + 0x18) >= 8
            ? *(const wchar_t* const*)((const char*)this + 4)
            : (const wchar_t*)((const char*)this + 4);
    }
};
}

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CCPartyHead {
public:
    char pad0[0x1e8];
};

class CCParty : public CCPartyHead, public SmartData::Attribute {
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

namespace EngineServices {
void* GetLog();
}

class Stub {
public:
    static bool ReturnFalse();
};

class Conversation {
public:
    char pad0[0x24];
    unsigned int dlgSize;
    unsigned int ownerId;
    unsigned int otherId;
    unsigned int playerId;
    int pad1[2];
    int startLine;
    std::wstring GetString_0x0();
    void AddParticipant(unsigned int objectId);
    bool PlayLine(int line);
    bool PlayStartLine();
};

// FUNCTION: 0x007F2370
bool Conversation::PlayStartLine()
{
    CCParty* party = g_clientExoApp->GetParty();
    SmartData::Attribute* attr = (SmartData::Attribute*)((char*)party + 0x1e8);
    playerId = attr->Get();
    AddParticipant(ownerId);
    AddParticipant(playerId);
    if (startLine != -1)
    {
        if (Stub::ReturnFalse())
        {
            ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\CConversation.cpp", 0x23c, 0x2b,
                L"RESREF: %ls STARTING_DIALOG: Starting on line %i", GetString_0x0().c_str(), startLine);
        }
        return PlayLine(startLine);
    }
    return false;
}
