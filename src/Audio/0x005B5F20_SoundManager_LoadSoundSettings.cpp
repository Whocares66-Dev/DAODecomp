// Candidate for 0x005B5F20 SoundManager::LoadSoundSettings.

class GdaStore;

class C2DASource {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual bool GetFloatByRowId(int row, unsigned int def, float* out);
    virtual bool GetIntByRowId(int row, unsigned int def, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules_data {
    int unk0;
    GdaStore* gdaStore;
};

struct CRules {
    CRules_data CRules_data;
};

extern CRules* g_rules;

class SoundManager {
public:
    char pad0[0x28];
    float stealthVolumeDb;
    float conversationDistanceScale;
    unsigned char field_0x30;
    unsigned char field_0x31;
    char pad1[2];
    int maxAmbientVoices;
    float listenerBalance;
    unsigned char field_0x3c;
    char pad2[3];
    int field_0x40;
    int field_0x44;
    int field_0x48;
    int field_0x4c;
    int field_0x50;

    bool LoadSoundSettings();
};

// FUNCTION: 0x005B5F20
bool SoundManager::LoadSoundSettings()
{
    CRules* r = g_rules;
    if (r) {
        GdaStore* store = r->CRules_data.gdaStore;
        if (store) {
            float fv;
            C2DASource* t = store->FindTable(0x111);
            if (!t) return false;
            {
                t->GetFloatByRowId(0, 0x3fc13de1, &stealthVolumeDb);
                bool ok = t->GetFloatByRowId(1, 0x3fc13de1, &fv);
                if (ok) {
                    maxAmbientVoices = (int)fv;
                }
                ok = t->GetFloatByRowId(9, 0x3fc13de1, &fv);
                if (fv > 0.0f && ok) {
                    field_0x30 = 1;
                }
                t->GetFloatByRowId(0xe, 0x3fc13de1, &conversationDistanceScale);
                ok = t->GetFloatByRowId(0xf, 0x3fc13de1, &fv);
                if (fv > 0.0f && ok) {
                    field_0x31 = 1;
                }
                ok = t->GetFloatByRowId(0x14, 0x3fc13de1, &fv);
                if (ok && (field_0x3c = 0, fv > 0.0f)) {
                    field_0x3c = 1;
                }
                t->GetFloatByRowId(0x11, 0x3fc13de1, &listenerBalance);
                C2DASource* t2 = store->FindTable(0x112);
                if (!t2) return false;
                {
                    t2->GetIntByRowId(0, 0x3fc13de1, &field_0x40);
                    t2->GetIntByRowId(1, 0x3fc13de1, &field_0x44);
                    t2->GetIntByRowId(5, 0x3fc13de1, &field_0x4c);
                    t2->GetIntByRowId(6, 0x3fc13de1, &field_0x50);
                    return t2->GetIntByRowId(10, 0x3fc13de1, &field_0x48);
                }
            }
        }
    }
    return false;
}

