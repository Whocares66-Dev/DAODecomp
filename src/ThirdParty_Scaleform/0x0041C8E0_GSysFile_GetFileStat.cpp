struct GFileStat {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

extern "C" int _stat64(const char* path, void* buffer);

class GSysFile {
public:
    static bool GetFileStat(GFileStat* stat, const char* path);
};

// FUNCTION: 0x0041C8E0
bool GSysFile::GetFileStat(GFileStat* stat, const char* path) {
    int buffer[14];
    int result = _stat64(path, buffer);
    if (result != 0) return false;
    stat->unk08 = buffer[8];
    stat->unk0C = buffer[9];
    stat->unk00 = buffer[10];
    stat->unk04 = buffer[11];
    stat->unk10 = buffer[6];
    stat->unk14 = buffer[7];
    return true;
}
