// Candidate for 0x00402E20 EclipseGame::InitializeConsole. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Console {
public:
    static void* Get();
};

class Stub {
public:
    bool ReturnTrue();
};

class EclipseGame : public Stub {
public:
    bool InitializeConsole();
};

// FUNCTION: 0x009ABC50
bool EclipseGame::InitializeConsole()
{
    Console::Get();
    return ReturnTrue();
}
