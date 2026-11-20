struct GFileStat { int lo; int hi; int unk8; int unkC; int unk10; int unk14; };
struct GSysFile { static bool GetFileStat(GFileStat* stat, const char* path); };
struct GFxFileOpener {
    __int64 vfunction3(const char* path);
};
// FUNCTION: 0x0090CF80
__int64 GFxFileOpener::vfunction3(const char* path) {
    GFileStat stat;
    if (GSysFile::GetFileStat(&stat, path)) return *(__int64*)&stat;
    int minusOne = -1;
    return (__int64)(unsigned int)minusOne | ((__int64)(unsigned int)minusOne << 32);
}
