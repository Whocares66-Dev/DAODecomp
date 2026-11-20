// Candidate for 0x00417250 FUN_00417250. Check: python tools/daocheck.py <this file>

struct GRefCountStandIn {
    int unk0;
    int refCount;
    bool IsReferenced() const;
};

// FUNCTION: 0x00417250
bool GRefCountStandIn::IsReferenced() const {
    return refCount ? true : false;
}
