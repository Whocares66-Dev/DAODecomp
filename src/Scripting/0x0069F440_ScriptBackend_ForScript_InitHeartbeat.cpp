// Candidate for 0x0069F440 ScriptBackend::ForScript_InitHeartbeat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ScriptBackend {
public:
    int pad0[0xc98 / 4];
    float heartbeatInterval;
    float heartbeatTimer;
    void ForScript_InitHeartbeat(float interval);
};

// FUNCTION: 0x0069F440
void ScriptBackend::ForScript_InitHeartbeat(float interval)
{
    heartbeatInterval = interval;
    heartbeatTimer = 0.0f;
}
