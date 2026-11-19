namespace ECResMan {
struct RIMSource {
    int pad0[0xd8 / 4];
    int unkD8;
    int pad1[(0x120 - 0xdc) / 4];
    RIMSource(void* path, int priority, unsigned char flag);
    static void* __stdcall Create(void* path, int priority, int unused, int unused2, unsigned char flag);
};
}

// FUNCTION: 0x004CE370
void* __stdcall ECResMan::RIMSource::Create(void* path, int priority, int unused, int unused2, unsigned char flag)
{
    return new RIMSource(path, priority, flag);
}
