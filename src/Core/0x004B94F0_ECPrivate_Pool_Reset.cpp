namespace ECPrivate {
class Pool {
public:
    virtual ~Pool();
    virtual bool FormatArena();
    virtual void Reset();
    unsigned int freeLists[20];
    wchar_t name[64];
    int id;
    void* arena;
    void* firstBlock;
    unsigned int arenaSize;
    unsigned int usableSize;
    unsigned int alignShift;
    unsigned int granule;
    int unkF0;
    int unkF4;
    int unkF8;
    unsigned char unkFC;
    unsigned char unkFD;
};
}

// FUNCTION: 0x004B94F0
void ECPrivate::Pool::Reset()
{
    name[0] = L'\0';
    id = -1;
    arena = 0;
    firstBlock = 0;
    arenaSize = 0;
    usableSize = 0;
    alignShift = 4;
    granule = 0x28;
    unkF8 = 1;
    unkF0 = 0;
    unkFC = 1;
    unkFD = 0;
    unkF4 = 0;
}
