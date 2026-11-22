class ArmyInfo;

namespace SmartData {
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void NotifyObservers();
    int Get();
    int* GetAddress_0xC();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    T* operator[](unsigned int index);
    int unk0; T* first; T* last;
    __forceinline unsigned count() const { return first ? (unsigned)(last-first) : 0; }
    __forceinline T& at(unsigned i) { if (i < count()) { T* const* p = (T* const*)&first; return (*p)[i]; } return s_default; }
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int size();
};
}

class Core {
public:
    template<class T> bool VectorContains(T* value);
};

class ArmyControl {
public:
    ArmyInfo* FindArmyInfoById(unsigned int id);
    int pad0[0x68 / 4];
    SmartData::Attribute armies;
    int pad6c[(0xb4 - 0x6c) / 4];
    ArmyInfo* defaultArmyInfo;
    void ForScript_SetPlotActionState(unsigned int id, int value);
};

// FUNCTION: 0x006FD150
void ArmyControl::ForScript_SetPlotActionState(unsigned int id, int value)
{
    ArmyInfo* army = FindArmyInfoById(id);
    ArmyInfo* local = army;
    if (army == 0) {
        return;
    }
    char* p = (char*)army;
    SmartData::Attribute* a = (SmartData::Attribute*)(p + 0x6c);
    int state = a->Get();
    *a->GetAddress_0xC() = value;
    a->NotifyObservers();
    if ((state == 0 || state == 2) && value == 1) {
        SmartData::Attribute* b = (SmartData::Attribute*)(p + 0x8c);
        *(unsigned char*)b->GetAddress_0xC() = 1;
        b->NotifyObservers();
        if (state != 0) {
            return;
        }
    } else if (value == 0) {
        SmartData::Attribute* self = (SmartData::Attribute*)&armies;
        std::vector<unsigned int>* vec = (std::vector<unsigned int>*)self->GetAddress_0xC();
        if (!reinterpret_cast<Core*>(vec)->VectorContains<unsigned int>((unsigned int*)&local)) {
            return;
        }
        unsigned int i = 0;
        if (vec->size() <= 0u) {
            return;
        }
        while (true) {
            unsigned int* ptr = (unsigned int*)&reinterpret_cast<ECBase::ECDynArray<ArmyInfo*>*>(vec)->at(i);
            unsigned int v = ((SmartData::Attribute*)((char*)(*(char**)ptr) + 0x5c))->Get();
            if (v == id) {
                break;
            }
            i++;
            if (i >= (unsigned int)vec->size()) {
                return;
            }
        }
        reinterpret_cast<ECBase::ECDynArray<ArmyInfo*>*>(vec)->at(i) = defaultArmyInfo;
        self->NotifyObservers();
        return;
    }
    if (state != 0) {
        return;
    }
    SmartData::Attribute* self = (SmartData::Attribute*)&armies;
    std::vector<unsigned int>* vec = (std::vector<unsigned int>*)self->GetAddress_0xC();
    if (reinterpret_cast<Core*>(vec)->VectorContains<unsigned int>((unsigned int*)&local)) {
        return;
    }
    if (vec->size() <= 0u) {
        return;
    }
    unsigned int i = 0;
    while (true) {
        unsigned int* ptr = (unsigned int*)&reinterpret_cast<ECBase::ECDynArray<ArmyInfo*>*>(vec)->at(i);
        if ((ArmyInfo*)*ptr == defaultArmyInfo) {
            break;
        }
        i++;
        if (i >= (unsigned int)vec->size()) {
            return;
        }
    }
    ArmyInfo** slot = (ArmyInfo**)reinterpret_cast<ECBase::ECDynArray<ArmyInfo*>*>(vec)->operator[](i);
    *slot = (ArmyInfo*)army;
    self->NotifyObservers();
}
