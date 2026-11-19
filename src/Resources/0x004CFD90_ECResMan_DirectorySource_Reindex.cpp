namespace ECResMan {
class ResMan {
public:
    void UnindexSourceByType(void* source);
    void IndexSourceByType(void* source);
};

ResMan* Manager();

class DirectorySource {
public:
    char pad0[0x8C];
    int unk8C;
    void Rescan();
    void Reindex(unsigned int unused);
};
}

// FUNCTION: 0x004CFD90
void ECResMan::DirectorySource::Reindex(unsigned int unused)
{
    if (unk8C != 0) {
        Manager()->UnindexSourceByType(this);
        Rescan();
        Manager()->IndexSourceByType(this);
    }
    unk8C = 0;
}
