// Candidate for 0x00651770 ScriptCommand::PRELOADCHARGEN. Check: python tools/daocheck.py <this file>

void ForScript_PreloadCharGen();

class ScriptCommand {
public:
    int PRELOADCHARGEN(int, int);
};

// FUNCTION: 0x00651770
int ScriptCommand::PRELOADCHARGEN(int, int)
{
    ForScript_PreloadCharGen();
    return 0;
}
