// Candidate for 0x005E5F40 CClientOptions::RestoreTabDefaults. Check: python tools/daocheck.py <this file>

class CClientOptions {
public:
    void CopyTabFrom(CClientOptions* src, unsigned int tab);
    void RestoreTabDefaults(unsigned int tab);
};

class Input {
public:
    static void ResetKeys();
};

extern CClientOptions* g_ClientOptionsDefaults;

// FUNCTION: 0x005E5F40
void CClientOptions::RestoreTabDefaults(unsigned int tab)
{
    CopyTabFrom(g_ClientOptionsDefaults, tab);
    if (tab == 2) {
        Input::ResetKeys();
    }
}
