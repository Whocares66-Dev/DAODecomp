namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class ArmyInfo {
public:
    char pad0[0x5c];
    SmartData::Attribute armyId;
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    static T s_default;
    unsigned int size() { return first == 0 ? 0 : last - first; }
    T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& operator[](unsigned i) { if (i < size()) return vec_at(i); return s_default; }
};
}

class ArmyControl {
public:
    char pad0[0x5c];
    ECBase::ECDynArray<ArmyInfo*> armyInfos;
    ArmyInfo* FindArmyInfoById(unsigned int id);
};

// FUNCTION: 0x006FCA50
ArmyInfo* ArmyControl::FindArmyInfoById(unsigned int id)
{
    ArmyInfo* result = 0;
    for (unsigned int i = 0; i < armyInfos.size(); ++i) {
        ArmyInfo** p = (i < armyInfos.size()) ? armyInfos.first + i : &ECBase::ECDynArray<ArmyInfo*>::s_default;
        if ((*p)->armyId.Get() == id) {
            result = armyInfos[i];
        }
    }
    return result;
}


