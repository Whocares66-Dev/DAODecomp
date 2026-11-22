#include <windows.h>
#include "C2DASource.h"
// CRules.h carries an older, partial C2DASource declaration.
#define C2DASource CRulesC2DASource
#include "CRules.h"
#undef C2DASource

class ArmyInfo;

namespace std {
template<class T> struct vector {
    void push_back(const T& value);
};
}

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
    C2DASource* table = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(0x8e));
    if (table != 0) {
        int count;
        // vf14 is the row-count slot, but the header has not typed its result.
        int initialCount = reinterpret_cast<int (__thiscall*)(C2DASource*)>((*reinterpret_cast<void***>(table))[5])(table);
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
