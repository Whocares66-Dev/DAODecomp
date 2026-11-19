// Candidate for 0x005D32F0 CRoom::~CRoom.

namespace std {
template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
struct wstring {
    int pad[7];
    ~wstring();
};
}

namespace Multithreading {
class Event {
public:
    ~Event();
    int handle;
};
}

namespace EC {
class ModelPlacementArray {
public:
    int unk0;
    int unk4;
    int unk8;
    ~ModelPlacementArray();
};
}

struct VisibilityListStub {
    void FUN_005198D0(int);
};

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    void QueueFreeLevelMemory(int level);
};

class CRoom : public IRoomLayout {
public:
    virtual ~CRoom();
    int pad0[(0x2E0 - 4) / 4];                 // +0x04 .. +0x2DF
    Multithreading::Event eventObj;            // +0x2E0
    std::vector<void*> field_2E4;              // +0x2E4
    int padF4;                                 // +0x2F4
    std::wstring rimName;                      // +0x2F8
    int pad1[(0x348 - 0x314) / 4];             // +0x314 .. +0x347
    std::vector<void*> pendingObjects;         // +0x348
    EC::ModelPlacementArray modelPlacements;   // +0x358
};

// FUNCTION: 0x005D32F0
CRoom::~CRoom()
{
    ((VisibilityListStub*)((char*)this + 0xB0))->FUN_005198D0(0);
    modelPlacements.unk4 = 0;
    QueueFreeLevelMemory(0);
}
