// Candidate for 0x006F4A40 Journal::BeginConversationRecord.

class ConversationRecord {
public:
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual ~ConversationRecord();
    char pad0[0x74 - 0x04];
    ConversationRecord();
};

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    void InsertAt(const T& value, unsigned int index);
    T* GetLast();
    __forceinline unsigned int Size() {
        if (first == 0) {
            return 0;
        }
        return last - first;
    }
};
}

namespace SmartData {
class Attribute {
public:
    int pad[7];
    ECBase::ECDynArray<ConversationRecord*>* GetAddress_0xC();
};
}

class Journal {
public:
    char pad0[0x188];
    SmartData::Attribute conversations;
    char pad1[0x1e8 - 0x188 - 0x1c];
    int maxConversationRecords;
    void BeginConversationRecord();
    __forceinline ECBase::ECDynArray<ConversationRecord*>* Add(ConversationRecord* r)
    {
        ECBase::ECDynArray<ConversationRecord*>* a = conversations.GetAddress_0xC();
        a->InsertAt(r, 0);
        return a;
    }
};

// FUNCTION: 0x006F4A40
void Journal::BeginConversationRecord()
{
    ECBase::ECDynArray<ConversationRecord*>* arr = Add(new ConversationRecord);
    ECBase::ECDynArray<ConversationRecord*>* cur = conversations.GetAddress_0xC();
    while (cur->Size() > (unsigned int)maxConversationRecords) {
        ConversationRecord* p = *arr->GetLast();
        if (arr->first != 0) {
            int n = arr->last - arr->first;
            if ((unsigned)n > 0) --arr->last;
        }
        delete p;
    }
}
