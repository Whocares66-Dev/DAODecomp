class SoundProjectMap {
public:
    bool LoadProject(void* name, bool precache);
};

class SoundManager {
public:
    char pad0[0x94];
    SoundProjectMap* projects;

    bool LoadProject(void* name, bool precache);
};

// FUNCTION: 0x005BA220
bool SoundManager::LoadProject(void* name, bool precache)
{
    SoundProjectMap* p = projects;
    bool result = false;
    if (p) {
        result = p->LoadProject(name, precache);
    }
    return result;
}
