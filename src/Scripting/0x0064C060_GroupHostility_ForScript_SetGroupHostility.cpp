class HostilityRow {
public:
    void AddHostileGroup(unsigned int group);
    bool RemoveHostileGroup(unsigned int group);
};

class AIMaster {
public:
    void RefreshPerceptionForGroupChange(unsigned int groupA, unsigned int groupB);
};

class GroupHostility {
public:
    int ForScript_GetGroupHostility(unsigned int a, unsigned int b);
    HostilityRow* FindHostilityRow(unsigned int group);
    HostilityRow* FindOrCreateHostilityRow(unsigned int group);
    int ForScript_SetGroupHostility(unsigned int a, unsigned int b, int c);
};

// FUNCTION: 0x0064C060
int GroupHostility::ForScript_SetGroupHostility(unsigned int a, unsigned int b, int c)
{
    AIMaster* master = reinterpret_cast<AIMaster*>(this);
    if (a == b) {
        return 0;
    }
    if (ForScript_GetGroupHostility(a, b) == c) {
        return 0;
    }
    HostilityRow* row;
    if (a > b) {
        row = FindHostilityRow(a);
        if (row == 0) {
            row = FindOrCreateHostilityRow(a);
            if (row == 0) {
                goto done;
            }
        }
        if (c == 1) {
            row->AddHostileGroup(b);
        } else {
            row->RemoveHostileGroup(b);
        }
    } else {
        if (b <= a) {
            goto done;
        }
        row = FindHostilityRow(b);
        if (row == 0) {
            row = FindOrCreateHostilityRow(b);
            if (row == 0) {
                goto done;
            }
        }
        if (c == 1) {
            row->AddHostileGroup(a);
        } else {
            row->RemoveHostileGroup(a);
        }
    }
done:
    master->RefreshPerceptionForGroupChange(a, b);
    return 1;
}
