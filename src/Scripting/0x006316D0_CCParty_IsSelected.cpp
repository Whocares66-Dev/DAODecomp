struct Core {
    template <class T> bool VectorContains(T* value);
};

class CCParty {
public:
    int pad0[0x184 / 4];
    Core selected;
    bool IsSelected(unsigned int id);
};

// FUNCTION: 0x006316D0
bool CCParty::IsSelected(unsigned int id)
{
    if (id != 0xffffffff) {
        return selected.VectorContains<unsigned int>(&id);
    }
    return false;
}
