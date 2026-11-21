// Candidate for 0x0073CB60 CCObject::RunCurrentCommand.

class SubAction;
class CCObject;

class Stub {
public:
    void** ListFrontOrDefault(void* pair);
    void SetDword_0x18(int value);
};

namespace ECBase {
template<class T> class ECList {
public:
    void** GetNext_0xC(void* iterator);
};
}

namespace std {
template<class T> struct _Tree_iterator { int unk0; int unk4; };
template<class T, class U> struct pair {
    T first;
    U second;
    pair();
};
}
typedef std::pair<std::_Tree_iterator<SubAction*>, bool> ActionIterator;

class SubAction {
public:
    int type;
    int unk4;
    int unk8;
    int elapsedMs;
    int unk10;
    int durationMs;
    int startDelayMs;
};

// SubActionPool.h currently defines SubAction without its timing fields.
// Keep the declarations local so the fields required by this function are represented.
class SubActionPool {
public:
    void Release(void* record);
};

class CSSubActionHandler {
public:
    virtual void vf0();
    virtual void vf4();
    virtual int Execute(CCObject* obj, SubAction* subAction);
    SubActionPool pool;
};

class AIMaster {
public:
    char pad0[0x70];
    CSSubActionHandler* subActionHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CurrentActionQueue {
public:
    int unk0;
    unsigned char clearedWhileRunning;
    char pad5[3];
    SubAction* running;
    ECBase::ECList<SubAction*> subActions;
    void RemoveSubAction(SubAction* command);
};

class CCObject {
public:
    char pad0[0x2dc];
    CurrentActionQueue* currentActionQueue;
    int RunCurrentCommand(int a, int b, unsigned int dt);
};

__forceinline int MaxInt(int a, int b) { return a < b ? b : a; }
// FUNCTION: 0x0073CB60
int CCObject::RunCurrentCommand(int a, int b, unsigned int dt)
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    CSSubActionHandler* handler = ai->subActionHandler;
    int ret = 1;
    unsigned int elapsed = 0;
    ActionIterator pr;
    Stub* list = (Stub*)&currentActionQueue->subActions;
    void** p = list->ListFrontOrDefault(&pr);
    SubAction* sa = (SubAction*)*p;
    if (pr.second != (unsigned char)ret) return ret;
    do {
        if (sa) {
            unsigned int delay = sa->startDelayMs;
            if ((int)delay > 0 && sa->durationMs > 0) {
                unsigned int t = delay;
                if ((int)delay <= (int)elapsed) t = elapsed;
                elapsed = t;
                int d = delay - dt;
                ((Stub*)sa)->SetDword_0x18(MaxInt(d, 0));
            }
            if (elapsed < dt && sa->startDelayMs == 0) {
                int dur = sa->durationMs;
                if (dur > 0 && sa->elapsedMs < dur) {
                    unsigned int el = sa->elapsedMs;
                    unsigned int end = dur - el + elapsed;
                    if (end >= dt) end = dt;
                    sa->elapsedMs -= elapsed;
                    sa->elapsedMs += end;
                    elapsed = end;
                }
                currentActionQueue->running = sa;
                ret = ai->subActionHandler->Execute(this, sa);
                currentActionQueue->running = 0;
                if (currentActionQueue->clearedWhileRunning) {
                    ret = -2;
                    currentActionQueue->clearedWhileRunning = 0;
                } else if (ret == 0) {
                    elapsed = dt;
                    goto next;
                }
                currentActionQueue->RemoveSubAction(sa);
                SubAction* tmp = sa;
                handler->pool.Release(&tmp);
                if (ret != 1) return ret;
                list = (Stub*)&currentActionQueue->subActions;
                p = list->ListFrontOrDefault(&pr);
                sa = (SubAction*)*p;
                continue;
            }
        }
next:
        p = currentActionQueue->subActions.GetNext_0xC(&pr);
        sa = (SubAction*)*p;
    } while (pr.second == 1);
    return ret;
}
