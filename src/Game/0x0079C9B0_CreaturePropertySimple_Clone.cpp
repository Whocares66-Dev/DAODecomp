void* operator_new(unsigned int size);

class CreaturePropertySimple {
public:
    void* CreaturePropertySimple_copy(CreaturePropertySimple* source, void* stats);
    void* Clone(void* stats);
};

// FUNCTION: 0x0079C9B0
void* CreaturePropertySimple::Clone(void* stats)
{
    CreaturePropertySimple* p = (CreaturePropertySimple*)operator_new(0x54);
    if (p != 0) {
        return p->CreaturePropertySimple_copy(this, stats);
    }
    return 0;
}
