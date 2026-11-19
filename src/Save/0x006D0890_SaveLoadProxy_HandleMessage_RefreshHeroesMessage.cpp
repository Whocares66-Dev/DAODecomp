// Candidate for 0x006D0890 SaveLoadProxy::HandleMessage_RefreshHeroesMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class SaveLoadProxy {
public:
    static void __stdcall RefreshHeroes(int);
    static bool __stdcall HandleMessage_RefreshHeroesMessage(int);
};

// FUNCTION: 0x006D0890
bool __stdcall SaveLoadProxy::HandleMessage_RefreshHeroesMessage(int)
{
    SaveLoadProxy::RefreshHeroes(0);
    return true;
}
