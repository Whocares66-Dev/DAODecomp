// Candidate for 0x006B8450 CCCreature::ForScript_SetGroupId.

class CCCreature {
public:
    int pad0[0x3C0 / 4];       // 0x000 - 0x3BF
    unsigned int groupId;      // 0x3C0
    void OnGroupChanged(unsigned int oldGroup, unsigned int newGroup);
    void ForScript_SetGroupId(unsigned int group);
};

// FUNCTION: 0x006B8450
void CCCreature::ForScript_SetGroupId(unsigned int group)
{
    unsigned int oldGroup = groupId;
    if (oldGroup != group) {
        groupId = group;
        OnGroupChanged(oldGroup, group);
    }
}
