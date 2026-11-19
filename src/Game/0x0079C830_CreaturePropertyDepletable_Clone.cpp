void* operator_new(unsigned int size);

class CreaturePropertyDepletable {
public:
    char pad0[0x78];
    void* CreaturePropertyDepletable_copy(void* source, void* stats);
    void* Clone(void* stats);
};

// FUNCTION: 0x0079C830
void* CreaturePropertyDepletable::Clone(void* stats)
{
    CreaturePropertyDepletable* p = (CreaturePropertyDepletable*)operator_new(0x7c);
    if (p != 0) {
        return p->CreaturePropertyDepletable_copy(this, stats);
    }
    return 0;
}
