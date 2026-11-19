// Candidate for 0x007C4300 MapNoteList::GetMapNotes. Check: python tools/daocheck.py <this file>

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(int freeMemory);
};
}

namespace SmartData {
template<class A, class B, class C, class D> class Attribute {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    ECBase::ECDynArray<unsigned int>* GetAddress_0xC();
    ~Attribute();
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class BaseAt1C {
public:
    virtual ~BaseAt1C();
};

class BaseAt20 {
public:
    virtual ~BaseAt20();
    char pad[0x38 - 4];
};

class SmartObject : public Messages::MessageObserver, public BaseAt1C, public BaseAt20 {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class MapNoteList : public SmartData::SmartObject {
public:
    MapNoteList();
    virtual ~MapNoteList();
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, int, int, int> mapNotes;
    char padTail[0x74 - 0x5c];
    static MapNoteList* s_instance;
    static void* GetMapNotes();
};

// FUNCTION: 0x007C4300
void* MapNoteList::GetMapNotes()
{
    if (s_instance == 0) {
        s_instance = new MapNoteList();
    }
    return (char*)s_instance + 0x58;
}
