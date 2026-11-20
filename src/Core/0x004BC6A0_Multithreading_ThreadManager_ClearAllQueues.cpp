extern void __cdecl _invalid_parameter_noinfo();

namespace Multithreading {

class TaskPriorityMap {
public:
    bool IsEmpty();
    void PopFront();
};

class Mutex {
public:
    char pad0[0x20];
    bool Lock(int timeout);
    bool Unlock();
};

class QueueSlot {
public:
    Mutex mutex;
    char pad1[4];
    TaskPriorityMap map;
};

// Stand-in for VC8's checked std::vector<QueueSlot*> (_SECURE_SCL)
class TaskQueueVector {
public:
    int alval;
    QueueSlot** first;
    QueueSlot** last;
    QueueSlot** endp;

    class iterator {
    public:
        TaskQueueVector* cont;
        QueueSlot** ptr;
        iterator(QueueSlot** p, TaskQueueVector* v) {
            if (!(v == 0 || (v->first <= p && p <= v->last))) _invalid_parameter_noinfo();
            cont = v;
            ptr = p;
        }
        QueueSlot*& operator*() const {
            if (cont == 0) _invalid_parameter_noinfo();
            if (!(ptr < cont->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        iterator& operator+=(int off) {
            if (cont == 0) _invalid_parameter_noinfo();
            if (!(ptr + off <= cont->last && ptr + off >= cont->first)) _invalid_parameter_noinfo();
            ptr += off;
            return *this;
        }
        iterator operator-(int off) const {
            iterator tmp = *this;
            return tmp += -off;
        }
    };

    unsigned size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    iterator begin() { return iterator(first, this); }
    iterator end() { return iterator(last, this); }
    QueueSlot*& front() { return *begin(); }
    QueueSlot*& back() { return *(end() - 1); }

    QueueSlot** Begin() { return !empty() ? &front() : 0; }
    QueueSlot** End() { return !empty() ? &back() + 1 : 0; }
};

class ThreadManager {
public:
    char pad0[0x14];
    TaskQueueVector taskQueues;
    bool ClearAllQueues();
};

}

// FUNCTION: 0x004BC6A0
bool Multithreading::ThreadManager::ClearAllQueues()
{
    for (QueueSlot** it = taskQueues.Begin(); it != taskQueues.End(); ++it) {
        QueueSlot* s = *it;
        s->mutex.Lock(-1);
        while (!s->map.IsEmpty()) {
            s->map.PopFront();
        }
        s->mutex.Unlock();
    }
    return true;
}
