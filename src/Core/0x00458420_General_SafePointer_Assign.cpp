namespace Multithreading {
class SynchSafePointerListBase {
public:
    void Remove(unsigned int id, unsigned char flag);
    void AddHolder(unsigned int id, bool flag);
};
}

namespace General {
class SafePointer {
public:
    void* target;
    unsigned char weak;
    SafePointer& Assign(void* object);
};
}

// FUNCTION: 0x00458420
General::SafePointer& General::SafePointer::Assign(void* object) {
    if (target != object) {
        if (target != 0) {
            int* vbt = *(int**)((char*)target + 0x4);
            Multithreading::SynchSafePointerListBase* list =
                (Multithreading::SynchSafePointerListBase*)((char*)target + 0x4 + vbt[1]);
            list->Remove((unsigned int)this, weak);
        }
        target = object;
        weak = 0;
        if (object != 0) {
            int* vbt = *(int**)((char*)object + 0x4);
            Multithreading::SynchSafePointerListBase* list =
                (Multithreading::SynchSafePointerListBase*)((char*)object + 0x4 + vbt[1]);
            list->AddHolder((unsigned int)this, 0);
        }
    }
    return *this;
}

