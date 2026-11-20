// Candidate for 0x0071E1D0 CCCreatureStats::RefreshQueuedAbilities.

class CDataArrays {
public:
    int GetInteger(unsigned int index);
    int GetObject(unsigned int index);
};

namespace std {
    struct _Tree_iterator { int node; int pad; };
    template<class A, class B> struct pair {
        A first;
        B second;
        pair();
    };
    template<class T> class vector {
    public:
        void _Tidy() throw();
        void push_back(void* value);
    };
}

namespace ECBase {
    template<class T> class ECList {
    public:
        T* GetPrev(void* cursor);
    };
    template<class T> class ECDynArray {
    public:
        T* data;
        int count;
        int capacity;
        int unk0C;
        ECDynArray(unsigned int count);
        ~ECDynArray() { ((std::vector<T>*)this)->_Tidy(); }
    };
}

template<class T> class ECStack : public ECBase::ECList<T> {
public:
    T* Top(void* out);
};

class CreatureAbilities {
public:
    void RefreshReadyFlags(void* list);
};

class CCObject {
public:
    int GetCurrentCommand();
};

class CCCreature : public CCObject {
public:
    char pad0[0x2cc];
    ECStack<int> stack;
};

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    char pad1[0x1b4 - 0x60];
    CreatureAbilities* creatureAbilities;
    void RefreshQueuedAbilities();
};

struct QueuedAbility {
    int a;
    int b;
};

// FUNCTION: 0x0071E1D0
void CCCreatureStats::RefreshQueuedAbilities() {
    if (creatureAbilities != 0) {
        ECBase::ECDynArray<void*> list(0);
        CCCreature* c = creature;
        if (c != 0) {
            ECStack<int>* st = &c->stack;
            std::pair<std::_Tree_iterator, bool> p;
            int* node = st->Top(&p);
            int cur = *node;
            while (p.second) {
                if (cur != 0 && *(char*)(cur + 2) == 0x19) {
                    QueuedAbility q;
                    q.a = ((CDataArrays*)*(int*)(cur + 4))->GetInteger(0);
                    q.b = ((CDataArrays*)*(int*)(cur + 4))->GetObject(1);
                    ((std::vector<QueuedAbility>*)&list)->push_back(&q);
                }
                node = st->GetPrev(&p);
                cur = *node;
            }
            int cmd = creature->GetCurrentCommand();
            if (cmd != 0 && *(char*)(cmd + 2) == 0x19) {
                QueuedAbility q;
                q.a = ((CDataArrays*)*(int*)(cmd + 4))->GetInteger(0);
                q.b = ((CDataArrays*)*(int*)(cmd + 4))->GetObject(1);
                ((std::vector<QueuedAbility>*)&list)->push_back(&q);
            }
        }
        creatureAbilities->RefreshReadyFlags(&list);
    }
}
