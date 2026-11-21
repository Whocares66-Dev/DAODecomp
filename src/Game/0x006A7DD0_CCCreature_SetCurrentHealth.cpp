class CCCreatureStats;
namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
    const T& GetAddress() const;
    int pad0[3];
    T value;
};
template<class T> __declspec(noinline) const T& Attribute<T>::GetAddress() const { return value; }
}
class CCCreatureStats {
public:
    void SetCurrent(unsigned int id, float value, int flag);
};
class CCCreature {
public:
    int pad0[0x7C4 / 4];
    SmartData::Attribute<CCCreatureStats*> stats;
    void SetCurrentHealth(int value, int flag);
};
// FUNCTION: 0x006A7DD0
void CCCreature::SetCurrentHealth(int value, int flag)
{
    if (stats.Get()) {
        stats.GetAddress()->SetCurrent(7, (float)value, flag);
    }
}
