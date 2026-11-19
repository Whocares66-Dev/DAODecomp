// Candidate for 0x004BFFF0 Clock::Microseconds.

class EngineServices {
public:
    unsigned __int64 GetMicroseconds();
};

extern EngineServices* g_services;

class Clock {
public:
    static unsigned __int64 Microseconds();
};

// FUNCTION: 0x004BFFF0
unsigned __int64 Clock::Microseconds()
{
    if (g_services != 0)
        return g_services->GetMicroseconds();
    return 0;
}
