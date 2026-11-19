class Resources {
public:
    int x;
    ~Resources();
};

class AmbientDialogEntry {
public:
    char* pad0[12];
    Resources faceResource;
    Resources bankResource;
    ~AmbientDialogEntry();
};

// FUNCTION: 0x006FE290
AmbientDialogEntry::~AmbientDialogEntry()
{
}
