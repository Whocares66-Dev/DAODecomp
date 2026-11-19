// Candidate for 0x006FE200 AmbientDialogEntry::AmbientDialogEntry.

class Conversation;

class Resources {
public:
    int x;
    Resources();
    ~Resources();
};

class AmbientDialogEntry {
public:
    unsigned int owner;
    unsigned int speaker;
    unsigned int listener;
    Conversation* conversation;
    float timer;
    double startTime;
    int floatyId;
    bool revertAnim;
    int line;
    bool armed;
    bool projectLoaded;
    Resources faceResource;
    Resources bankResource;
    AmbientDialogEntry(unsigned int owner, void* conversation, double time);
    ~AmbientDialogEntry();
};

// FUNCTION: 0x006FE200
AmbientDialogEntry::AmbientDialogEntry(unsigned int owner, void* conversation, double time)
    : owner(owner), speaker(0xffffffff), listener(0xffffffff),
      conversation((Conversation*)conversation), timer(0.0f), startTime(time),
      floatyId(-1), revertAnim(false), line(-1), armed(false), projectLoaded(false)
{
}
