struct TagFieldOwner
{
    unsigned GetDword_0x20() const;
};

struct ExceptionIterator
{
    TagFieldOwner *owner;
    int index;
    bool FUN_004223B0(char *name, int length, unsigned *error);
};

namespace Fesl
{
struct FeslDate
{
    virtual __forceinline ~FeslDate() throw()
    {
    }
    unsigned char day, month;
    unsigned short year;
};
struct FeslDateTime : FeslDate
{
    unsigned char hour, minute, second;
    FeslDateTime &operator=(const FeslDateTime &);
};
} // namespace Fesl

struct FeslAlloc
{
    void FUN_0041CEC0(void *pointer, int bytes);
};
struct Elem
{
    int data[8];
};
struct FeslVector
{
    Elem *first, *last, *end;
    FeslAlloc alloc;
    void FUN_00438ED0(Elem *begin, Elem *end);
    __forceinline ~FeslVector() throw()
    {
        FUN_00438ED0(first, last);
        if (first)
            alloc.FUN_0041CEC0(first, (end - first) * sizeof(Elem));
    }
};

struct FeslData
{
    virtual __forceinline ~FeslData() throw()
    {
    }
    FeslVector values;
    int unk14;
    char key[32];
    int unk38;
};
struct FeslRecord : FeslData
{
    char name[32];
    int unk5C, unk60, count;
    Fesl::FeslDateTime date;
    bool unk74;
    FeslRecord(const FeslRecord &);
};

struct Achievement
{
    char name[32];
    unsigned ownerLow, ownerHigh;
    int valid, unk2C, count;
    Fesl::FeslDateTime date;
    Achievement();
};
struct FeslIterator
{
    TagFieldOwner *owner;
    int index;
    FeslIterator(TagFieldOwner *);
    bool FUN_004263A0(Achievement *);
};
struct FeslLookup
{
    FeslLookup *FUN_00439C00(const char *);
    FeslRecord *FUN_00439AD0(const char *);
};
struct Context
{
    int unk0;
    char key[32];
    char name[32];
    int unk44[5];
    Fesl::FeslDateTime date;
    bool FUN_00436F30();
    void FUN_0043E110(TagFieldOwner *, int);
};
struct Listener
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(Context *, int);
};
typedef void (Listener::*Callback)(Context *, int);

struct FeslContainer
{
    void FUN_00437E20(Callback, Context *, int);
};
struct FeslObject : FeslLookup
{
    int pad0[40];
    FeslContainer callbacks;
    int FUN_00437650(int);
    void FUN_0043D000(FeslRecord *);
};
struct Service
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual FeslObject *Get();
};
extern Service *DAT_00C1D9E4;
int FUN_0041E7B0(int, int, int);

// Applies the achievement response and notifies listeners of its status.
// FUNCTION: 0x0043E110
void Context::FUN_0043E110(TagFieldOwner *input, int)
{
    int result;
    unsigned status = input->GetDword_0x20();
    ExceptionIterator exceptions;
    exceptions.index = 0;
    exceptions.owner = input;
    int recordStorage[sizeof(FeslRecord) / sizeof(int)];
    int nameBuffer[8];
    while (!status && exceptions.FUN_004223B0((char *)nameBuffer, sizeof(nameBuffer), &status))
    {
    }
    if (!status)
    {
        FeslLookup *lookup = DAT_00C1D9E4->Get();
        FeslLookup *group = lookup->FUN_00439C00(key);
        if (group)
            group = (FeslLookup *)group->FUN_00439AD0(name);
        const FeslRecord *entry = (FeslRecord *)group;

        FeslRecord &record = *(FeslRecord *)recordStorage;
        record.FeslRecord::FeslRecord(*entry);
        if (!record.unk74 && FUN_00436F30())
        {
            ++record.count;
            DAT_00C1D9E4->Get()->FUN_0043D000(&record);
        }
        FeslIterator iterator(input);
        int achievementStorage[sizeof(Achievement) / sizeof(int)];
        Achievement &achievement = *(Achievement *)achievementStorage;
        achievement.Achievement::Achievement();
        if (iterator.FUN_004263A0(&achievement))
        {
            record.date = achievement.date;
            date = achievement.date;
            Service *service = DAT_00C1D9E4;
            service->Get()->FUN_0043D000(&record);
        }
        FUN_0041E7B0('ACHI', 'EVNG', 0);
        FeslObject *object = DAT_00C1D9E4->Get();
        result = object->FUN_00437650(0);
        FeslObject *notify = DAT_00C1D9E4->Get();
        notify->callbacks.FUN_00437E20(&Listener::vf14, this, result);
        achievement.~Achievement();
        record.FeslRecord::~FeslRecord();
    }
    else
    {
        if (input->GetDword_0x20() == 0x4a4c)
        {
            FeslObject *object = DAT_00C1D9E4->Get();
            result = object->FUN_00437650(-710);
            FeslObject *notify = DAT_00C1D9E4->Get();
            notify->callbacks.FUN_00437E20(&Listener::vf14, this, result);
        }
        else
        {
            unsigned error = status;
            FeslObject *object = DAT_00C1D9E4->Get();
            result = object->FUN_00437650(error);
            FeslObject *notify = DAT_00C1D9E4->Get();
            notify->callbacks.FUN_00437E20(&Listener::vf14, this, result);
        }
    }
}
