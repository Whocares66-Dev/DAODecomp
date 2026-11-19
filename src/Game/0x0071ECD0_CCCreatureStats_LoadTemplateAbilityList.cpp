class CResGFF {
public:
    int GetList(void* outList, void* structHandle, char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
    int ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue);
};

class CCCreatureStats {
public:
    char pad0[0x10];
    void AddAbility(unsigned int ability, int type, int a3);
    void LoadTemplateAbilityList(void* gff, void* structure, int type);
};

// FUNCTION: 0x0071ECD0
void CCCreatureStats::LoadTemplateAbilityList(void* gff, void* structure, int type) {
    char* label = 0;
    char* label_00 = 0;
    CResGFF* g = (CResGFF*)gff;
    if (type == 2) {
        label = "SpellList";
        label_00 = "SpellNumber";
    } else if (type == 1) {
        label = "TalentList";
        label_00 = "TalentNumber";
    } else if (type == 3) {
        label = "SkillList";
        label_00 = "SkillID";
    }
    CCCreatureStats* self = this;
    char local_18[20];
    unsigned int local_20;
    int local_1c;
    int iVar1 = g->GetList(local_18, structure, label);
    if (iVar1 != 0) {
        unsigned int index = 0;
        unsigned int uVar2 = g->GetListCount(local_18);
        if (uVar2 > 0) {
            do {
                iVar1 = g->GetListElement(&local_20, local_18, index);
                if (iVar1 != 0) {
                    uVar2 = g->ReadFieldINT(&local_20, label_00, &local_1c, -1);
                    if (uVar2 != 0xffffffff) {
                        self->AddAbility(uVar2, type, -1);
                    }
                }
                index = index + 1;
                uVar2 = g->GetListCount(local_18);
            } while (index < uVar2);
        }
    }
}
