class CreaturePropertySimple {
public:
    int pad[21];
    __declspec(noinline) bool IsModified();
};

bool CreaturePropertySimple::IsModified()
{
    return pad[0] != 0;
}

class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
    float modifier;
    float modifierAsCleared;
    bool IsModified();
};

// FUNCTION: 0x0079C460
bool CreaturePropertyAttribute::IsModified()
{
    if (CreaturePropertySimple::IsModified() || modifier != modifierAsCleared)
        return true;
    return false;
}
