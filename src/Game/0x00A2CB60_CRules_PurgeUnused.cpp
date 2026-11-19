// Candidate for 0x00A2CB60 CRules::PurgeUnused.

class PlaceableStateTableCache {
public:
    void PurgeUnused();
};

class CRules {
public:
    int unk0;
    int unk4;
    PlaceableStateTableCache* unk8;
    void PurgeUnused();
};

// FUNCTION: 0x00A2CB60
void CRules::PurgeUnused()
{
    if (unk8) {
        unk8->PurgeUnused();
    }
}
