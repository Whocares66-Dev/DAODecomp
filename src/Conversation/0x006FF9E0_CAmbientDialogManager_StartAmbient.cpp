namespace stdext {
template<class K, class V>
struct hash_map {
    void insert(void* result, const void* value);
};
}

class TimeSource {
public:
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual double GetTime();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0xb4];
    TimeSource* timeSource;
};

class AmbientDialogEntry {
public:
    AmbientDialogEntry(unsigned int owner, void* conversation, double time);
    char pad0[0x2d];
    bool flag;
    char pad1[0x38 - 0x2e];
};

void* operator_new(unsigned int size);

__forceinline double NowFrom(EclipseGame* game)
{
    return game->timeSource->GetTime();
}

class CAmbientDialogManager {
public:
    void StartAmbient(int ownerId, void* conversation, bool flag);
    void Clear(int id, bool flag, int unk);

    int unk0;
    stdext::hash_map<unsigned int, int> entries;
};

// FUNCTION: 0x006FF9E0
void CAmbientDialogManager::StartAmbient(int ownerId, void* conversation, bool flag)
{
    int result[3];
    Clear(ownerId, false, 0);
    AmbientDialogEntry* entry = new AmbientDialogEntry(ownerId, conversation, NowFrom(EclipseGame::Get()));
    entry->flag = flag;
    struct { unsigned int key; AmbientDialogEntry* value; } pair;
    pair.key = ownerId;
    pair.value = entry;
    entries.insert(result, &pair);
}
