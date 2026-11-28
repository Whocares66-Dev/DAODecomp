// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include <Stub.h>
#include <Online/DatedRecord.h>
#include <Fesl/Allocator.h>
#include <Fesl/FeslDate.h>
#include <Fesl/FeslUnknown_0042F830.h>

struct FeslAchievement
{
    char name[32];
    int a, b, c, d;
    int count;
    int dateStorage[3];
    FeslAchievement(); // 0x00421F70
};

struct FUN_0041CCF0
{
    Stub *owner;
    int index;
    FUN_0041CCF0(Stub *);
};

struct FeslIterator : FUN_0041CCF0
{
    FeslIterator(Stub *s) : FUN_0041CCF0(s)
    {
    }
    bool FUN_004263A0(FeslAchievement *);
};

struct ExceptionIterator
{
    Stub *owner;
    int index;
    bool FUN_004223B0(char *, int, int *);
};

struct FeslTreeNode
{
};
struct FeslTree
{
    int pad[3];
    FeslTreeNode *head;
    int rest[313];
    FeslTree *FUN_00439420();
    unsigned *FUN_0043BF50(unsigned *);
    void FUN_00438600(FeslTreeNode *);
};

struct FeslErrorMap
{
    virtual ~FeslErrorMap()
    {
        tree.FUN_00438600(tree.head);
    }
    virtual void vf04();
    virtual void vf08();
    FeslTree tree;
    FeslErrorMap()
    {
        tree.FUN_00439420();
    }
};

struct FeslResult
{
    virtual void destroy(int);
    virtual const char *getName();
    virtual const char *getGroup();
    int pad[16];
    int count;
    int pad48[4];
    Fesl::FeslDateTime date;
    bool FUN_00436F30();
};

struct FeslHandler
{
    virtual void destroy(int);
    virtual void f();
    virtual FeslResult *get(const void *);
};

struct FeslLookup
{
    void *FUN_00439AD0(const char *);
    void *FUN_00439C00(const char *);
};

struct FeslElem
{
    int pad[8];
};
struct RangeCleanup
{
    void FUN_00438ED0(FeslElem *, FeslElem *);
};
struct FeslAlloc
{
    void FUN_0041CEC0(void *, int);
};

extern int DAT_00AE56F8;
extern int DAT_00AE8840;

struct FeslRecord
{
    int vtable;
    FeslElem *first;
    FeslElem *last;
    FeslElem *end;
    FeslAlloc alloc;
    int pad[20];
    int count;
    int dateStorage[3];
    bool flag;
    FeslRecord(const FeslRecord &other); // 0x0043C3A0
    __forceinline ~FeslRecord()
    {
        dateStorage[0] = (int)&DAT_00AE8840;
        vtable = (int)&DAT_00AE56F8;
        ((RangeCleanup *)&first)->FUN_00438ED0(first, last);
        if (first)
            alloc.FUN_0041CEC0(first, (end - first) * 32);
    }
};

struct FeslService
{
    int FUN_00437650(int);
};

extern Fesl::FeslUnknown_0042F830 *DAT_00C1D9E4;
int FUN_0041E7B0(int, int, int);
void FUN_00432070();

struct FeslCallbacks
{
    void FUN_004380E0(void (*)(), FeslHandler *, int, void *);
};

struct FeslObject : FeslLookup
{
    int pad[40];
    FeslCallbacks callbacks;
    void FUN_0043D000(void *);
    void FUN_0043D390(Stub *, FeslHandler *);
    __forceinline FeslRecord *Find(const char *name, const char *group)
    {
        FeslLookup *lookup = (FeslLookup *)FUN_00439C00(group);
        if (!lookup)
            return 0;
        return (FeslRecord *)lookup->FUN_00439AD0(name);
    }
};

// Processes achievement results and notifies the registered callbacks.
// FUNCTION: 0x0043D390
void FeslObject::FUN_0043D390(Stub *input, FeslHandler *handler)
{
    FeslErrorMap map;
    if (!input->IsDwordSet_0x20())
    {
        struct
        {
            unsigned key;
            ExceptionIterator it;
        } ex;
        ex.it.owner = input;
        ex.it.index = 0;
        char name[32];
        name[0] = 0;
        int error = 0;
        while (ex.it.FUN_004223B0(name, 32, &error))
        {
            ex.key = (unsigned)handler->get(name);
            int val = error;
            *map.tree.FUN_0043BF50(&ex.key) = val;
            name[0] = 0;
            error = 0;
        }
        FeslIterator iter(input);
        struct
        {
            int recordStorage[30];
            FeslAchievement achievement;
        } loopVars;
        FeslAchievement &achievement = loopVars.achievement;
        while (iter.FUN_004263A0(&achievement))
        {
            FeslResult *result = handler->get(&achievement);
            result->count = achievement.count;
            result->date = *(Fesl::FeslDateTime *)achievement.dateStorage;
            FeslRecord *found = Find(result->getName(), result->getGroup());
            FeslRecord &record = *(FeslRecord *)loopVars.recordStorage;
            record.FeslRecord::FeslRecord(*found);
            if (!record.flag && result->FUN_00436F30())
            {
                ++record.count;
                FUN_0043D000(&record);
            }
            record.FeslRecord::~FeslRecord();
        }
        FUN_0041E7B0(0x41434849, 0x45564e47, 0);
        FeslService *service = (FeslService *)DAT_00C1D9E4->GetManager0();
        int status = service->FUN_00437650(0);
        callbacks.FUN_004380E0(FUN_00432070, handler, status, &map);
    }
    else if (input->GetDword_0x20() == 0x4a4c)
    {
        FeslService *service = (FeslService *)DAT_00C1D9E4->GetManager0();
        int status = service->FUN_00437650(-710);
        callbacks.FUN_004380E0(FUN_00432070, handler, status, &map);
    }
    else
    {
        unsigned code = input->GetDword_0x20();
        FeslService *service = (FeslService *)DAT_00C1D9E4->GetManager0();
        int status = service->FUN_00437650(code);
        callbacks.FUN_004380E0(FUN_00432070, handler, status, &map);
    }
    handler->destroy(0);
    Fesl::Allocator::GetInstance()->vf08_Free(handler, 2);
}
