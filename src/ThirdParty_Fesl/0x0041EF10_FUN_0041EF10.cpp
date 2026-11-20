// Logger: virtual slots 4 and 5 are the log writers.
struct Logger {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Print(const char* text);
    virtual void Printf(int level, const char* fmt, ...);
};

extern Logger* DAT_00C1D9E8;

struct ClubManagerParameters {
    int unk0;
    const char** clubAttributes;
    unsigned int clubAttributeCount;
    const char** clubMemberAttributes;
    unsigned int clubMemberAttributeCount;
    int maxMyClubCount;

    void Dump();
};

// Dumps the ClubManagerParameters to the log.
// FUNCTION: 0x0041EF10
void ClubManagerParameters::Dump()
{
    Logger* log = DAT_00C1D9E8;
    log->Print("  ClubManagerParameters:\n");
    log->Printf(0, "\tmaxMyClubCount %d\n", maxMyClubCount);
    log->Printf(0, "\tclubAttributeCount: %d\n", clubAttributeCount);
    for (unsigned int i = 0; i < clubAttributeCount; i++)
        log->Printf(0, "\t\t%d) clubAttribute Name: \"%s\"\n", i, clubAttributes[i]);
    log->Printf(0, "\tclubMemberAttributeCount: %d\n", clubMemberAttributeCount);
    for (unsigned int i = 0; i < clubMemberAttributeCount; i++)
        log->Printf(0, "\t\t%d) clubMemberAttribute Name: \"%s\"\n", i, clubMemberAttributes[i]);
}
