struct Vec {
    int b;
    int e;
    int count() const {
        if (b == 0) return 0;
        return (e - b) >> 2;
    }
};

class CClientOptions {
public:
    char pad0[0x570];
    Vec tabs;
    void CopyTabFrom(CClientOptions* src, unsigned int tab);
    void RevertAll();
};

extern CClientOptions* g_ClientOptionsSaved;

// FUNCTION: 0x005E5F60
void CClientOptions::RevertAll()
{
    for (unsigned int i = 0; i < (unsigned int)tabs.count(); ++i) {
        CopyTabFrom(g_ClientOptionsSaved, i);
    }
}
