class SoundProjectMap {
public:
    unsigned char FUN_005B82A0(void* name, unsigned char force);
};

class SoundManager {
public:
    char pad0[0x94];
    SoundProjectMap* projects;

    unsigned char UnloadProject(void* name, unsigned char force);
};

// FUNCTION: 0x005B8630
unsigned char SoundManager::UnloadProject(void* name, unsigned char force)
{
    unsigned char r = 0;
    if (projects != 0) {
        r = projects->FUN_005B82A0(name, force);
    }
    return r;
}
