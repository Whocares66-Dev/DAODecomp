namespace ECResMan {
class DirectorySource {
public:
    DirectorySource(void* name, unsigned char subfolders, int priority, void* skip, unsigned char watch, int baseArg);
    static void* __stdcall CreateLoose(void* name, int priority, void* skip, unsigned char watch, int baseArg);
    char pad0[0xC4];
};
}

// FUNCTION: 0x004D00C0
void* __stdcall ECResMan::DirectorySource::CreateLoose(void* name, int priority, void* skip, unsigned char watch, int baseArg)
{
    return new DirectorySource(name, 0, priority, 0, watch, baseArg);
}
