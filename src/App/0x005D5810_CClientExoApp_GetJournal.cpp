class Journal;

class CCModule {
public:
    char pad0[0x490];
    Journal* journal;
};

class CClientExoApp {
public:
    CCModule* GetModule();
    Journal* GetJournal();
};

// FUNCTION: 0x005D5810
Journal* CClientExoApp::GetJournal()
{
    Journal* result = 0;
    if (GetModule() != 0) {
        result = GetModule()->journal;
    }
    return result;
}
