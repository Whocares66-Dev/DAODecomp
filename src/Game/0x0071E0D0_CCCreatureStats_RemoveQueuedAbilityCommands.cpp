namespace std {
    template<class T> struct _Tree_iterator { void* a; void* b; };
    template<class A, class B> struct pair {
        pair();
        A first;
        B second;
    };
    template<class T> class vector {
    public:
        vector(unsigned int n);
        void push_back(const T& v);
        void _Tidy() throw();
        ~vector() { _Tidy(); }
        unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
        static T s_default;
        T& operator[](unsigned int i) { if (first == 0 || i >= size()) return s_default; return first[i]; }
        int alloc;
        T* first;
        T* last;
        T* end;
    };
}

namespace ECBase {
    template<class T> class ECList {
    public:
        T* GetPrev(void* it);
    };
}

template<class T> class ECStack : public ECBase::ECList<T> {
public:
    T* Top(void* it);
};

class CDataArrays {
public:
    int GetInteger(unsigned int index);
};

class CCObject {
public:
    char pad0[0x2cc];
    ECStack<int> queue;
    void ForScript_RemoveCommand(short commandId);
};

class CCCreature : public CCObject {};

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    void RemoveQueuedAbilityCommands(int ability);
};

// FUNCTION: 0x0071E0D0
void CCCreatureStats::RemoveQueuedAbilityCommands(int ability) {
    ECStack<int>* q = &this->creature->queue;
    std::pair<std::_Tree_iterator<int>, bool> it;
    int* p = q->Top(&it);
    unsigned short* cur = (unsigned short*)*p;
    std::vector<unsigned short> ids(0);
    if (it.second) {
        int target = ability;
        unsigned char type = 0x19;
        do {
            if (cur != 0 && ((unsigned char*)cur)[2] == type) {
                // Preserve the loop-carried command filter after a successful type check.
                type = ((unsigned char*)cur)[2] == type ? type : 0x19;
                CDataArrays* d = *(CDataArrays**)((char*)cur + 4);
                if (d->GetInteger(0) == target) {
                    ability = *cur;
                    ids.push_back(*(unsigned short*)&ability);
                }
            }
            p = q->GetPrev(&it);
            cur = (unsigned short*)*p;
        } while (it.second);
    }
    for (unsigned int i = 0; i < ids.size(); ++i) {
        this->creature->ForScript_RemoveCommand(ids[i]);
    }
}
