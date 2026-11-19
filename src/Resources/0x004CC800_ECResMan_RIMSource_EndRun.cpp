// Candidate for 0x004CC800 ECResMan::RIMSource::EndRun.

namespace ECResMan {
struct ResourceSource_data { int unk0; };
struct ResMan {
    void ReleaseSource(ResourceSource_data* p);
};
struct ResourceSource {
    int unk0;
    void RemoveReference();
};
struct RIMSource : ResourceSource {
    ResourceSource_data ResourceSource_data;
    int GetLoadPhase();
    void EndRun();
};
ResMan* Manager();
}

// FUNCTION: 0x004CC800
void ECResMan::RIMSource::EndRun()
{
    ResourceSource::RemoveReference();
    if (GetLoadPhase() == 3) {
        ECResMan::ResourceSource_data* p = &ResourceSource_data;
        ECResMan::Manager()->ReleaseSource(p);
    }
}
