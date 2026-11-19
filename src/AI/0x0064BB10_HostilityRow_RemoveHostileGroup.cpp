namespace ECBase {
template <class T>
class ECDynArray {
public:
    void RemoveAt(unsigned int index);
};
}

class HostilityRow {
public:
    int FindGroupIndex(unsigned int group);
    int RemoveHostileGroup(unsigned int group);
    int unk0;
    ECBase::ECDynArray<unsigned int>* groups;
};

// FUNCTION: 0x0064BB10
int HostilityRow::RemoveHostileGroup(unsigned int group) {
    if (groups != 0) {
        int index = FindGroupIndex(group);
        if (index != -1) {
            groups->RemoveAt(index);
            return true;
        }
    }
    return false;
}
