// Candidate for 0x007C37A0 CCCombatData::CCCombatData.

#include "CombatTreeSetRecord.h" // verified class header (tools/adopt.py)
namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    void ReserveIfAboveSize(unsigned int n);
};
} // namespace ECBase

namespace std
{
template <class T> class vector
{
  public:
    int pad[4];
    vector();
    explicit vector(unsigned int count);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std

class CCCombatData
{
  public:
    int combatState;
    unsigned int attackTargetId;
    unsigned char mainHandDrawn;
    unsigned char offHandDrawn;
    unsigned char templateWeaponsDrawn;
    char pad0;
    std::vector<void *> threatTable;
    CombatTreeSetRecord weaponSetRecord;
    int unk58;
    int weaponStyle;
    int aimLoopDuration;
    int attackDuration;
    std::vector<void *> impactEffects;
    CCCombatData();
};

// FUNCTION: 0x007C37A0
CCCombatData::CCCombatData() : impactEffects(0)
{
    combatState = 0;
    attackTargetId = 0xffffffff;
    mainHandDrawn = 0;
    offHandDrawn = 0;
    templateWeaponsDrawn = 0;
    unk58 = 0;
    aimLoopDuration = 0;
    weaponStyle = 0;
    attackDuration = 0;
    ((ECBase::ECDynArray<void *> *)&impactEffects)->ReserveIfAboveSize(5);
}
