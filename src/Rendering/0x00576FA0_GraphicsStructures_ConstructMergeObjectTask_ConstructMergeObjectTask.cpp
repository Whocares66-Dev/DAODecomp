namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
private:
    int pad[7];
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
};

template<class T>
class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
private:
    int pad[4];
};
}

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline(float timeout);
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

class ConstructMergeObjectTask : public GraphicsStructures::ConstructTask {
public:
    ConstructMergeObjectTask(void* event, const ECBase::ECDynArray<ECBase::ECString>& partNames,
                             const std::wstring& nameArg, int limit, int pool, int w0, int w1, int w2);
    virtual ~ConstructMergeObjectTask();
    virtual int Execute(float timeout);
private:
    void* unk1C;
    ECBase::ECDynArray<ECBase::ECString>* unk20;
    std::wstring name;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
};
}

// FUNCTION: 0x00576FA0
GraphicsStructures::ConstructMergeObjectTask::ConstructMergeObjectTask(void* event, const ECBase::ECDynArray<ECBase::ECString>& partNames,
        const std::wstring& nameArg, int limit, int pool, int w0, int w1, int w2)
    : GraphicsStructures::ConstructTask(5), unk1C(event), unk20(0), name(nameArg)
{
    unk40 = w0;
    unk44 = w1;
    unk48 = w2;
    unk4C = limit;
    unk50 = pool;
    unk20 = new ECBase::ECDynArray<ECBase::ECString>(partNames);
}
