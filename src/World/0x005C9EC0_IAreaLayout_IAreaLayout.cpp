namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Core {
class PointerArray {
public:
    int items;
    void Free();
    ~PointerArray() throw();
};
}

class Resources {
public:
    int pad;
    void Release();
    ~Resources() { Release(); }
};

class RoomBoundsMap {
public:
    ~RoomBoundsMap();
};

class TreeMap {
public:
    int unk0;
    void* head;
    int size;
    int unk0C[2];
    void* erase(void* retIter, void* firstCont, void* firstNode, void* lastCont, void* lastNode);
    ~TreeMap() {
        int it[2];
        void* first = *(void**)head;
        erase(it, this, first, this, head);
        void* node = head;
        operator delete(node);
        head = 0;
        size = 0;
    }
};

class IAreaLayout {
public:
    virtual ~IAreaLayout();
    virtual unsigned int GetRoomCount();
    virtual void RoomAt();
    virtual void* GetRoomAtIndex(int index);
    virtual void* GetRoomById(int id);
    virtual void* GetLayoutChunk();
    virtual bool Load(void* name, int arg2);
    virtual void Clear();

    char pad0[0xc];
    std::wstring s10;
    std::wstring s2c;
    char pad1[0x420 - 0x48];
    Resources res420;
    Core::PointerArray rooms;
    int roomCount;
    std::wstring s42c;
    TreeMap map448;
    RoomBoundsMap rbm45c;
};

// FUNCTION: 0x005C9EC0
IAreaLayout::~IAreaLayout()
{
    Clear();
}
