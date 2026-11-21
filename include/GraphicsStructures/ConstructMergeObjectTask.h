#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
private:
    int pad[7];
};
}
namespace ECBase {
class ECString { int pad[7]; };
template<class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray&);
private:
    int pad[4];
};
}
class QueueOwner;
namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float timeout) = 0;
    virtual Task* RemoveFromQueue(QueueOwner* owner);
    virtual int GetStageCount();
private:
    int pad[5];
};
}
namespace GraphicsStructures {
class ConstructTask : public Multithreading::Task {
public:
    ConstructTask(int kind) : Multithreading::Task(kind) { unk18 = 0; }
    int unk18;
};
class ConstructMergeObjectTask : public ConstructTask {
public:
    ConstructMergeObjectTask();
    ConstructMergeObjectTask(void* event, const ECBase::ECDynArray<ECBase::ECString>& partNames, const std::wstring& nameArg, int limit, int pool, int w0, int w1, int w2);
    virtual ~ConstructMergeObjectTask();
    virtual int Execute(float timeout);
    void Reset(void* event, const ECBase::ECDynArray<ECBase::ECString>& partNames, const std::wstring& name, int limit, int pool, int w0, int w1, int w2);
private:
    void* unk1C;
    ECBase::ECDynArray<ECBase::ECString>* unk20;
    std::wstring name;
    int unk40, unk44, unk48, unk4C, unk50;
};
}

