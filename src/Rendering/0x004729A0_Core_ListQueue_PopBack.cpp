namespace std {
template<class T> class list {
public:
    void* erase(void* out, void* owner, void* where);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace Core {
class ListNode {
public:
    int unk0;
    ListNode* link;
    int value;
};

class ListQueue {
public:
    int unk0;
    ListNode* head;
    int size;
    int unkC;
    int PopBack();
};
}

// FUNCTION: 0x004729A0
int Core::ListQueue::PopBack()
{
    if (this->size != 0) {
        ListNode* last = this->head->link;
        if (last == this->head) {
            _invalid_parameter_noinfo();
        }
        if (last == this->head) {
            _invalid_parameter_noinfo();
        }
        int v = last->value;
        ListNode* where = this->head->link;
        if (where == this->head) {
            _invalid_parameter_noinfo();
        }
        int outBuf[2];
        ((std::list<unsigned short>*)this)->erase(outBuf, this, where);
        return v;
    }
    return this->unkC;
}
