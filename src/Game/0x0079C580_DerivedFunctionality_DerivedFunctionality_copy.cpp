// Candidate for 0x0079C580 DerivedFunctionality::DerivedFunctionality_copy.

class CreatureProperties;

class DerivedFunctionality {
public:
    DerivedFunctionality(void *stats, int linkIndex);
    DerivedFunctionality(void *source, void *stats);
    virtual ~DerivedFunctionality();
    int engineLink;
    CreatureProperties *owner;
    bool evaluating;
};

// FUNCTION: 0x0079C580
DerivedFunctionality::DerivedFunctionality(void *source, void *stats)
{
    DerivedFunctionality *src = (DerivedFunctionality *)source;
    engineLink = src->engineLink;
    owner = src->owner;
    evaluating = src->evaluating;
    if (stats != 0) {
        owner = (CreatureProperties *)stats;
    }
}
