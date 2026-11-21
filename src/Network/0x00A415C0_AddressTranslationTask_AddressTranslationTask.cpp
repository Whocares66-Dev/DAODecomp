namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float) = 0;
    virtual Task* RemoveFromQueue(void*);
    virtual int GetStageCount();
    int unk04[5];
};
}
struct NetHolder;
namespace std {
class string {
public:
    int unk0;
    volatile char buf[16];
    unsigned size14;
    volatile unsigned cap18;
    string() { cap18 = 15; size14 = 0; buf[0] = 0; }
    ~string();
    void assign(const string&, unsigned, unsigned);
};
}
class AddressTranslationTask : public Multithreading::Task {
public:
    AddressTranslationTask(NetHolder* owner, const std::string& hostName);
    virtual ~AddressTranslationTask();
    virtual int Execute(float);
    NetHolder* holder18;
    std::string unk1C;
};
// FUNCTION: 0x00A415C0
AddressTranslationTask::AddressTranslationTask(NetHolder* owner, const std::string& hostName)
    : Multithreading::Task(4)
{
    holder18 = owner;
    unk1C.assign(hostName, 0, 0xffffffff);
}

