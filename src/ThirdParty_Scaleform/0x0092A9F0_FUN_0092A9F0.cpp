struct Candidate {
    char pad[0xc4];
    unsigned short unkC4;
    void UpdateFlag(bool enabled);
};

// Toggle bit 0x20 in the word at +0xC4.
// FUNCTION: 0x0092A9F0
void Candidate::UpdateFlag(bool enabled)
{
    if (enabled)
        unkC4 |= 0x20;
    else
        unkC4 &= 0xffdf;
}
