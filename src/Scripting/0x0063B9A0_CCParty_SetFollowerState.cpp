class CCParty {
public:
    void Add(unsigned int id);
    int Remove(unsigned int id, bool force);
    bool AddToPool(unsigned int id, int state);
    bool RemoveFromPartyPool(unsigned int id, bool force);
    void SetFollowerState(unsigned int id, int state);
};

// FUNCTION: 0x0063B9A0
void CCParty::SetFollowerState(unsigned int id, int state)
{
    switch (state) {
    case 0:
        if (Remove(id, false)) {
            RemoveFromPartyPool(id, false);
        }
        return;
    case 1:
    case 7:
        AddToPool(id, state);
        Add(id);
        return;
    case 2:
    case 3:
    case 5:
        if (Remove(id, false)) {
            AddToPool(id, state);
        }
        return;
    }
}
