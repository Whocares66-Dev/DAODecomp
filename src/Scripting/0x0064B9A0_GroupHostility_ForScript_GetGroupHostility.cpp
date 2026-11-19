class HostilityRow {
public:
    int IsHostileTo(unsigned int group);
};

class GroupHostility {
public:
    HostilityRow* FindHostilityRow(unsigned int group);
    int ForScript_GetGroupHostility(unsigned int a, unsigned int b);
};

// FUNCTION: 0x0064B9A0
int GroupHostility::ForScript_GetGroupHostility(unsigned int a, unsigned int b)
{
    if (a != b) {
        unsigned int group = a;
        if (a <= b)
            group = b;
        HostilityRow* row = FindHostilityRow(group);
        if (row != 0) {
            if (!(a < b))
                a = b;
            return row->IsHostileTo(a);
        }
    }
    return 0;
}
