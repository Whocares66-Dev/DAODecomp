namespace SmartData {
class Attribute {
public:
    char pad0[0xc];
    int unkC;
    int Get();
};
}

class AnimBase {
public:
    bool HasAnyLodSlot();
};

class LodComponent {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual AnimBase* GetAnim();
};

class CCCreature {
public:
    char pad0[0xc60];
    unsigned int* unkC60;
};

class LodOwner {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual CCCreature* GetCreature();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void vfd0();
    virtual void vfd4();
    virtual void vfd8();
    virtual void vfdc();
    virtual void vfe0();
    virtual void vfe4();
    virtual void vfe8();
    virtual void vfec();
    virtual void vff0();
    virtual void vff4();
    virtual void vff8();
    virtual void vffc();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10c();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11c();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12c();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13c(bool b);
    virtual void vf140();
    virtual void vf144(int band);
    virtual void vf148();
    virtual void vf14c();
    SmartData::Attribute attr;
    char pad0[0x70 - 0x14];
    LodComponent model;
    char pad1[0x244 - 0x74];
    float unk244;
};

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class CClientExoApp {
public:
    bool IsObjectInDialogOrCutscene(unsigned int objectId);
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;
extern float g_objectShowDistance;
extern float g_creatureShowDistance;

struct LodEntry {
    int id;
    float dist;
};

class LodBand {
public:
    void EvictOverBudget();
};

class LodManager {
public:
    char pad0[0x5c];
    float bandData[4 * 15];
    char pad1[0x15c - 0x14c];
    bool unk15C;
    void PutInBand(LodEntry* entry, int band, LodOwner* obj);
};

// Store the rounded cost and also pass it to the band total.
__forceinline float StoreCost(volatile float* out, float value)
{
    *out = value;
    return value;
}

// FUNCTION: 0x006184E0
void LodManager::PutInBand(LodEntry* entry, int band, LodOwner* obj)
{
    int entryId = entry->id;
    int index = band * 15;
    if (entryId == -1) {
        return;
    }
    float* totalCost = &bandData[index + 3];
    do {
        if (obj == 0) {
            return;
        }
        if (obj->attr.Get() != entryId) {
            return;
        }
        float previousCost = *totalCost;
        float sum;
        *totalCost = StoreCost(&sum, obj->unk244 + *totalCost);
        if (band == 3) {
            goto placed;
        }
        if (totalCost[1] + (volatile float&)sum > totalCost[-1]) {
            ((LodBand*)(totalCost - 3))->EvictOverBudget();
        }
        if (*totalCost <= totalCost[-1]) {
            goto placed;
        }
        *totalCost = previousCost;
        band++;
        totalCost += 15;
        entryId = entry->id;
    } while (entryId != -1);
    return;
placed:
    obj->vf144(band);
    obj->vf14c();
    if (!unk15C) {
        AnimBase* a = obj->model.GetAnim();
        if (a != 0 && a->HasAnyLodSlot()) {
            unk15C = true;
        }
    }
    unsigned int objectId = obj->attr.Get();
    if (!g_clientExoApp->IsObjectInDialogOrCutscene(objectId)) {
        bool visible;
        CCCreature* creature = obj->GetCreature();
        if (creature != 0) {
            if (entry->dist < g_creatureShowDistance) {
                visible = true;
            } else {
                visible = false;
                if (entry->dist < 60.0 && (creature = obj->GetCreature(), creature->unkC60 != 0) &&
                    g_clientExoApp->GetParty() != 0) {
                    creature = obj->GetCreature();
                    objectId = creature->unkC60[1];
                    visible = g_clientExoApp->GetParty()->IsInParty(objectId) != 0;
                }
            }
        } else {
            visible = entry->dist < g_objectShowDistance;
        }
        obj->vf13c(visible);
    }
    int* counter = (int*)&bandData[band * 15 + 5];
    (*counter)++;
    return;
}

