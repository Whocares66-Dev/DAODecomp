class HostilityRow {
public:
    int IsHostileTo(unsigned int group);
};

struct AICreature {
    char pad0[0x3b8];
    int unk3B8;
    int unk3BC;
    unsigned int group3C0;
};

class GroupHostility {
public:
    int IsCreatureHostileToGroup(unsigned int group, void* creature);
    HostilityRow* FindHostilityRow(unsigned int group);
};

// FUNCTION: 0x0064B9E0
int GroupHostility::IsCreatureHostileToGroup(unsigned int group, void* creature)
{
    if (creature == 0) {
        return 0;
    }
    AICreature* c = (AICreature*)creature;
    unsigned int groupId = c->group3C0;
    int result = 0;
    if (group == groupId) {
        return 0;
    }
    unsigned int hi = group;
    if (group > groupId) {
        hi = group;
    } else {
        hi = groupId;
    }
    HostilityRow* row = FindHostilityRow(hi);
    if (row != 0) {
        if (group < groupId) {
            groupId = group;
        }
        result = row->IsHostileTo(groupId);
    }
    if (c->unk3B8 != 0) {
        result = c->unk3BC;
    }
    return result;
}
