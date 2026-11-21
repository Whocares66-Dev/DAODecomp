#include <windows.h>

class ArmyInfo;
class C2DASource;

namespace std {
template<class T> struct vector {
    void push_back(const T& value);
};
}

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int GetRowCount();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnId, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int pad0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

void* operator new(unsigned int size);

class ArmyInfo {
public:
    ArmyInfo(int armyId, int actionSet);
    int pad[0xe8 / 4];
};

class ArmyControl {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ArmyControl();
    int pad0[0x54 / 4];
    std::vector<ArmyInfo*> armyInfos;
    void LoadArmyInfosFromGda();
    __forceinline void AddArmyInfo(ArmyInfo* info) { armyInfos.push_back(info); }
};

// FUNCTION: 0x006FDA30
void ArmyControl::LoadArmyInfosFromGda()
{
    RegisterClass();
    C2DASource* table = g_rules->gdaStore->FindTable(0x8e);
    if (table != 0) {
        int count;
        int initialCount = table->GetRowCount();
        // Keep the loop bound in its stack slot while testing the returned snapshot.
        *(volatile int*)&count = initialCount;
        int row = 0;
        if (initialCount > 0) {
            int id;
            int actionSet;
            do {
                bool both = table->GetIntByRowIndex(row, 0x66fbc936, &id);
                both &= table->GetIntByRowIndex(row, 0x16a3cb96, &actionSet);
                if (both && id != 0 && actionSet != 0) {
                    AddArmyInfo(new ArmyInfo(id, actionSet));
                }
                ++row;
            } while (row < count);
        }
    }
}
