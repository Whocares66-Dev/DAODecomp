#include "SmartData/IAttribute.h"
class ArmyInfo;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operatorAt(unsigned i) { return this->operator[](i); }
    void Clear(bool freeMemory);
    __forceinline T& operator[](unsigned i) {
        if(i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
namespace SmartData {
class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    int Get();
    void* GetAddress_0xC();
    virtual void Set(int value);
    int unk4, unk8, unkC;
};
}
class ArmyInfo {
public:
    int pad0[0x58/4];
    int actionSet;
    int pad5C[4];
    SmartData::Attribute state;
};
class ArmyControl {
public:
    int pad0[0x58/4];
    ECBase::ECDynArray<ArmyInfo*> armyInfos;
    SmartData::Attribute armies;
    int pad78[3];
    SmartData::Attribute actionSet, enabled, newActionSet;
    ArmyInfo* defaultArmyInfo;
    void ForScript_SetPlotActionSet(int value);
};
// FUNCTION: 0x006FDB40
void ArmyControl::ForScript_SetPlotActionSet(int value) {
    *(int*)actionSet.GetAddress_0xC() = value;
    actionSet.NotifyObservers();
    if (value == 0) {
        ((ECBase::ECDynArray<unsigned>*)armies.GetAddress_0xC())->Clear(false);
        return;
    }
    newActionSet.Set(1);
    SmartData::Attribute* attr = &armies;
    ECBase::ECDynArray<ArmyInfo*>* list = (ECBase::ECDynArray<ArmyInfo*>*)attr->GetAddress_0xC();
    ((ECBase::ECDynArray<unsigned>*)list)->Clear(false);
    for(unsigned i = 0; i < armyInfos.size(); ++i) {
        if(armyInfos[i]->state.Get() && armyInfos[i]->actionSet == value)
            list->push_back(armyInfos[i]);
    }
    for(unsigned i = list->size(); i < 5; ++i) list->push_back(defaultArmyInfo);
    attr->NotifyObservers();
}

