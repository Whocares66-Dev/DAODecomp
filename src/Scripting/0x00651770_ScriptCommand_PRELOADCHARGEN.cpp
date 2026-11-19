// Candidate for 0x00651770 ScriptCommand::PRELOADCHARGEN. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct ScriptBackend {
    static void ForScript_PreloadCharGen();
};

class ScriptCommand {
public:
    int PRELOADCHARGEN(int, int);
};

// FUNCTION: 0x00651770
int ScriptCommand::PRELOADCHARGEN(int, int)
{
    ScriptBackend::ForScript_PreloadCharGen();
    return 0;
}
