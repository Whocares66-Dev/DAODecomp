class HostilityRow {
public:
    void AddHostileGroup(unsigned int group);
    bool RemoveHostileGroup(unsigned int group);
};

class AIMaster {
public:
    void* FindHostilityRow(unsigned int group);
    void* FindOrCreateHostilityRow(unsigned int group);
    void RefreshPerceptionForGroupChange(unsigned int groupA, unsigned int groupB);
};

class ScriptBackend {
public:
    int pad0[1];
    int ForScript_GetGroupHostility(unsigned int a, unsigned int b);
    int ForScript_SetGroupHostility(unsigned int a, unsigned int b, int c);
};

// FUNCTION: 0x0064C060
int ScriptBackend::ForScript_SetGroupHostility(unsigned int a, unsigned int b, int c)
{
    AIMaster* master = reinterpret_cast<AIMaster*>(this);
    if (a == b) {
        return 0;
    }
    if (ForScript_GetGroupHostility(a, b) == c) {
        return 0;
    }
    void* row;
    if (a > b) {
        row = master->FindHostilityRow(a);
        if (row == 0) {
            row = master->FindOrCreateHostilityRow(a);
            if (row == 0) {
                goto done;
            }
        }
        if (c == 1) {
            reinterpret_cast<HostilityRow*>(row)->AddHostileGroup(b);
        } else {
            reinterpret_cast<HostilityRow*>(row)->RemoveHostileGroup(b);
        }
    } else {
        if (b <= a) {
            goto done;
        }
        row = master->FindHostilityRow(b);
        if (row == 0) {
            row = master->FindOrCreateHostilityRow(b);
            if (row == 0) {
                goto done;
            }
        }
        if (c == 1) {
            reinterpret_cast<HostilityRow*>(row)->AddHostileGroup(a);
        } else {
            reinterpret_cast<HostilityRow*>(row)->RemoveHostileGroup(a);
        }
    }
done:
    master->RefreshPerceptionForGroupChange(a, b);
    return 1;
}
