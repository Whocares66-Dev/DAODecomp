namespace std {
class wstring {
public:
    void* unk0;
    wchar_t buffer[8];
    unsigned size;
    unsigned capacity;

    wstring();
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class String;
namespace ECBase {
class ECString : public std::wstring {
public:
    ECString() {}
    ECString(const char* text) : std::wstring(text) {}
    using std::wstring::operator=;

    bool operator==(const ECString& other);
    String Trim(const wchar_t* chars);
    unsigned Crc32();
};
}

class String : public std::wstring {
public:
    ECBase::ECString ToLowerAscii();
};

class SoundName : public std::wstring {};
struct Vec3 { float x, y, z; };
struct SoundPlayParams {
    int flags;
    float volume;
    float pitch;
    char pad0[0xd - 0xc];
    unsigned char occludable;
    char pad1[2];
    float paramValue;
    int name;
};

class SoundEventInstance {
public:
    char pad0[0xbd];
    unsigned char occludable;
    char pad1[0xc8 - 0xbe];

    SoundEventInstance();
    ~SoundEventInstance();
    bool Resolve(void* name, bool loadProject, bool precache, int mode);
    void PinProject(bool pin);
    void Set3DPosition(void* position);
    void SetVolume(float db);
    void SetPitchOffset(float pitch);
    bool SetParameter(void* name, float value, int arg);
    bool Start(int startArg, bool cutsceneScale);
};

void operator_delete(void* p);


class C2DASource {
public:
    virtual ~C2DASource();
    virtual bool IsLoaded() = 0;
    virtual bool Load() = 0;
    virtual bool Reset() = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual void vf14() = 0;
    virtual int FindColumn(unsigned int columnHash) = 0;
    virtual int FindRow(int rowId) = 0;
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* out) = 0;
    virtual bool GetFloatByRowId(unsigned int row, unsigned int column, float* out) = 0;
    virtual bool GetIntByRowId(unsigned int row, unsigned int column, int* out) = 0;
    virtual bool GetBoolByRowId(unsigned int row, unsigned int column, unsigned char* out) = 0;
};

class GdaStore {
public:
    char pad0[0x34];
    GdaStore();
    ~GdaStore();
    C2DASource* FindTable(unsigned int tableId);
    void LoadEnvironmentTables();
    void Load();
};


class CRules {
public:
    virtual ~CRules();
    GdaStore* gdaStore;
    bool GetString(unsigned table, unsigned row, unsigned column, void* value);
    bool GetStringByRowId(int table, int row, int column, void* value);
};

extern CRules* g_rules;

class SoundManager {
public:
    bool PlayWeaponHitSound(int soundMatType, int surfaceMaterial, Vec3* position);
    bool PlayOneShot(SoundName* path, void* position, bool loadProject, SoundPlayParams* params);
};

bool CRules::GetStringByRowId(int tableId, int rowId, int columnId, void* outString)
{
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(tableId);
    if (table && rowId >= 0) {
        return table->GetStringByRowId(rowId, columnId, outString);
    }
    return false;
}
bool SoundManager::PlayOneShot(SoundName* path, void* pos, bool loadProject, SoundPlayParams* params)
{
    bool result = false;
    SoundEventInstance* inst = 0;
    if (path->size == 0) {
        return false;
    } else {
        inst = new SoundEventInstance();
        if (inst->Resolve(path, loadProject, false, 0)) {
            inst->PinProject(false);
            if (pos != 0) {
                inst->Set3DPosition(pos);
            }
            bool cutscene = false;
            if (params != 0) {
                if (params->flags & 1) {
                    inst->SetVolume(params->volume);
                }
                if (params->flags & 2) {
                    inst->SetPitchOffset(params->pitch);
                }
                cutscene = (params->flags & 4) > 0;
                if (params->flags & 8) {
                    inst->occludable = params->occludable;
                }
                if (params->flags & 0x10) {
                    inst->SetParameter(&params->name, params->paramValue, 0);
                }
            }
            if (inst->Start(0, cutscene)) {
                result = true;
            }
        }
        if (!result && inst != 0) {
            inst->~SoundEventInstance();
            operator_delete(inst);
        }
    }
    return result;
}

// FUNCTION: 0x005BCAB0
bool SoundManager::PlayWeaponHitSound(int soundMatType, int surfaceMaterial, Vec3* position)
{
    ECBase::ECString material;
    if (g_rules->GetString(0x9c, surfaceMaterial, 0xb49ca166, &material)) {
        if (material.size == 0 || material == "INVALID") {
            material = std::wstring("Unknown");
        }

        unsigned column = material.Trim(L" \t").ToLowerAscii().Crc32();
        SoundName path;
        if (reinterpret_cast<CRules*>(this)->GetStringByRowId(0x9a, soundMatType, column, &path)) {
            return PlayOneShot(&path, position, false, 0);
        }
    }
    return false;
}

