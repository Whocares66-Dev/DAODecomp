namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    int pad[8];
    ~Mutex();
};
}

namespace std {
template<class T> struct vector;
template<> struct vector<void*> {
    void* first;
    void* last;
    void* end;
    void* unk0C;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<> struct vector<unsigned int> {
    void* first;
    void* last;
    void* end;
    void* unk0C;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class IAreaLayout {
public:
    IAreaLayout();
    char pad0[0x42C];
    virtual ~IAreaLayout();
    virtual unsigned int GetRoomCount();
    virtual void RoomAt();
    virtual void* GetRoomAtIndex(int index);
    virtual void* GetRoomById(int id);
    virtual void* GetLayoutChunk();
    virtual bool Load(void* name, int arg2);
    virtual void Clear();
};

namespace Graphics { class ISceneInstance; }
class RoomStateListener;

struct Vec3f {
    float x;
    float y;
    float z;
    Vec3f() : x(0.0), y(0.0), z(0.0) {}
};

namespace EC {
class ChunkManager : public IAreaLayout {
public:
    ChunkManager();
    char pad1[0x4B0 - 0x430];
    Multithreading::Mutex mutex4B0;
    std::vector<unsigned int> field4D0;
    Graphics::ISceneInstance* scene4E0;
    RoomStateListener* listener4E4;
    std::vector<void*> viewers4E8;
    std::vector<void*> field4F8;
    int f508;
    int f50C;
    bool flag510;
    char pad3[0x520 - 0x511];
    Vec3f v520;
    char pad5[0x530 - 0x52C];
    int f530;
    int f534;
    int f538;
    int f53C;
    int f540;
    char pad4[0x550 - 0x544];
    Vec3f v550;
    char pad7[0x560 - 0x55C];
    bool useViewers560;
    bool f561;
    char pad6[0x570 - 0x562];
    Vec3f v570;
    char pad8[0x580 - 0x57C];
    bool f580;
    bool f581;
    bool f582;
    bool f583;
    bool f584;
    virtual ~ChunkManager();
    virtual void* GetLayoutChunk();
};
}

// FUNCTION: 0x005C9FD0
EC::ChunkManager::ChunkManager()
    : mutex4B0(true, 0), field4D0(0), scene4E0(0), listener4E4(0), viewers4E8(0), field4F8(0),
      f508(0), f50C(0), flag510(false), v520(), f530(0), f534(0), f538(0), f53C(0), f540(0),
      v550(), useViewers560(true), f561(false), v570(), f580(false), f581(false), f582(false),
      f583(false), f584(false)
{
}
