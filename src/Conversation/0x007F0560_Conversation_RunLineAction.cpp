class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    bool GetLineActionPlotTest(unsigned int line);
    int GetLineActionPlotFlag(unsigned int line);
    void * GetLineActionPlotGuid(unsigned int line);
    int GetLineActionScriptParameter(unsigned int line);
    void * GetLineActionScript(unsigned int line);
    bool RunAction(const wchar_t *script, int scriptParameter, const wchar_t *plotGuid, int plotFlag, bool plotValue);
    bool RunLineAction(int line);
};

// FUNCTION: 0x007F0560
bool Conversation::RunLineAction(int line)
{
    Conversation* d = reinterpret_cast<Conversation*>(reinterpret_cast<char*>(this) + 0x20);
    return RunAction((const wchar_t*)d->GetLineActionScript(line),
                     d->GetLineActionScriptParameter(line),
                     (const wchar_t*)d->GetLineActionPlotGuid(line),
                     d->GetLineActionPlotFlag(line),
                     d->GetLineActionPlotTest(line));
}
