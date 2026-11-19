void* operator_new(unsigned int size);

class CreaturePropertyDepletable {
public:
    CreaturePropertyDepletable(const CreaturePropertyDepletable& source, void* stats);
    void* Clone(void* stats);
    char pad0[0x78];
};

inline void* operator new(unsigned int, void* where) { return where; }

// FUNCTION: 0x0079C830
void* CreaturePropertyDepletable::Clone(void* stats)
{
    void* mem = operator_new(0x7c);
    if (mem != 0) {
        return new (mem) CreaturePropertyDepletable(*this, stats);
    }
    return 0;
}
