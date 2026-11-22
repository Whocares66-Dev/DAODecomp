extern "C" void __cdecl _invalid_parameter_noinfo(void);
// Candidate for 0x007B0170 PartyTactics::HandleMessage_ValidateActionMessage.

namespace SmartData {
class Attribute {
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
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetValue(int v);
    int Get();
    int unk[3];
};
}

class PartyTacticEntry {
public:
    int pad0[0x68 / 4];
    SmartData::Attribute a68;
    int pad1[0x10 / 4];
    SmartData::Attribute a88;
    int pad2[0x10 / 4];
    SmartData::Attribute a8;
    SmartData::Attribute b8;
    SmartData::Attribute c8;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return at(i);
        return s_default;
    }
};
}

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
    virtual void vf9();
    virtual void GetIntByRowId(int rowId, unsigned int key, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class Stub {
public:
    int pad[7];
    void* GetAddress_0xC();
};

class PartyTactics {
public:
    int pad0[0x58 / 4];
    unsigned int ownerId;
    int pad1[0x10 / 4];
    Stub tacticsList;
    static bool IsCommandValid(unsigned int creature, int target, int conditionBase, int command, int param, unsigned int item);
    bool HandleMessage_ValidateActionMessage(void* message);
};

__forceinline PartyTacticEntry** ElementAt(void* list, unsigned int idx)
{
    return &(*(ECBase::ECDynArray<PartyTacticEntry*>*)list)[idx];
}

// FUNCTION: 0x007B0170
bool PartyTactics::HandleMessage_ValidateActionMessage(void* message)
{
    void* pvVar1 = message;
    void* pvVar3 = tacticsList.GetAddress_0xC();
    int local_8 = 0;
    PartyTacticEntry** piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
    int iVar4 = (*piVar5)->a88.Get();
    C2DASource* table = g_rules->gdaStore->FindTable(0x89);
    if (table != 0) {
        table->GetIntByRowId(iVar4, 0x56bb2ec7, &local_8);
    }
    if (!PartyTactics::IsCommandValid(ownerId,
        (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->a68.Get(), local_8,
        (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->a8.Get(),
        (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->b8.Get(),
        (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->c8.Get())) {
        piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
        (*piVar5)->a8.SetValue(0);
        piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
        (*piVar5)->b8.SetValue(0);
        piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
        (*piVar5)->c8.SetValue(-1);
    }
    return true;
}
