#pragma once

struct NetHolder {
    int pad[0x32];
    void* sub;
};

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


namespace NetworkStrings {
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
    virtual ~AddressTranslationTask();  // slot 0, 0x00A41640
    virtual int Execute(float unused);  // override slot 2, matched, 0x00A41560
    AddressTranslationTask(NetHolder* owner, const NetworkStrings::string& hostName);
    NetHolder* holder18;  // +0x18 own, 2 files
    NetworkStrings::string unk1C;  // +0x1C own, 1 files; also: int unk1C (own, 1 files); overlapped by weaker: int[5] unk20 +0x20, unsigned unk34 +0x34
};



