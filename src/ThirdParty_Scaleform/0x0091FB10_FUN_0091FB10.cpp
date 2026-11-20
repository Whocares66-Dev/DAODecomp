// Candidate for 0x0091FB10 FUN_0091FB10. Check: python tools/daocheck.py <this file>
// Distance from a value to the range [start, start+count) of a two-field object: signed distance below start, 0 inside, distance above the end.

struct UnknownRange {
    int start;   // +0x00
    int count;   // +0x04
    int FUN_0091FB10(int param) const;
};

// FUNCTION: 0x0091FB10
int UnknownRange::FUN_0091FB10(int param) const {
    if (param >= start && param <= start + count - 1) return 0;
    if (param < start) return start - param;
    return count - param + start;
}
