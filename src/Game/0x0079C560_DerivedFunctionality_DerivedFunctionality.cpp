// Candidate for 0x0079C560 DerivedFunctionality::DerivedFunctionality.

class CreatureProperties;

class DerivedFunctionality {
public:
    DerivedFunctionality(void *stats, int linkIndex);
    virtual ~DerivedFunctionality();
    int engineLink;
    CreatureProperties *owner;
    bool evaluating;
};

// FUNCTION: 0x0079C560
DerivedFunctionality::DerivedFunctionality(void *stats, int linkIndex)
{
    engineLink = linkIndex;
    owner = (CreatureProperties *)stats;
    evaluating = false;
}
