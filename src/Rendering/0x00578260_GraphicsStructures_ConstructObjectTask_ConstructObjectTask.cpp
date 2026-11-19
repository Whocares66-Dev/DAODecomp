namespace std {
class wstring {
public:
    ~wstring();
    void operator=(const wstring& s);
    int pad0[7];
};
template<class T> class vector {
public:
    void _Tidy(unsigned char built);
    int pad0[4];
};
}

struct MeshLightmapRecord;

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline(float timeout);
    virtual int Execute(float timeout);
    virtual void RemoveFromQueue();
};
}

namespace GraphicsStructures {

class ObjectParams {
public:
    ObjectParams();
    ~ObjectParams();
    std::wstring name;
    std::wstring name2;
    int unk38;
    void* name3;
    void* variant;
    std::wstring word;
    std::wstring pool;
    std::vector<MeshLightmapRecord> meshes;
};

class ConstructTask : public Multithreading::Task {
public:
    ConstructTask() : Multithreading::Task(5) { unk18 = 0; }
    int pad0[5];
    int unk18;
};

class ConstructObjectTask : public ConstructTask {
public:
    ConstructObjectTask(void* event, void* name, void* name2, int a, int b, int c, void* name3, void* variant, int word, int pool);
    virtual ~ConstructObjectTask();
    virtual int Execute(float timeout);
    void* unk1C;
    ObjectParams unk20;
    int unkAC;
    int unkB0;
};

}

// FUNCTION: 0x00578260
GraphicsStructures::ConstructObjectTask::ConstructObjectTask(void* event, void* name, void* name2, int a, int b, int c, void* name3, void* variant, int word, int pool)
    : ConstructTask(), unk1C(event)
{
    unkAC = a;
    unkB0 = b;
    unk20.name = *(std::wstring*)name;
    unk20.name2 = *(std::wstring*)name2;
    unk20.unk38 = c;
    unk20.name3 = name3;
    unk20.variant = variant;
    unk20.word = *(std::wstring*)word;
    unk20.pool = *(std::wstring*)pool;
    unk20.meshes._Tidy(0);
}
