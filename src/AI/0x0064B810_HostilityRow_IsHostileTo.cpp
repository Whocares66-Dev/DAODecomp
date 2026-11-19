// Candidate for 0x0064B810 HostilityRow::IsHostileTo. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class HostilityRow {
public:
    int FindGroupIndex(unsigned int group);
    int IsHostileTo(unsigned int group);
    int unk0;
    int unk4;
};

// FUNCTION: 0x0064B810
int HostilityRow::IsHostileTo(unsigned int group) {
    return FindGroupIndex(group) != -1;
}
