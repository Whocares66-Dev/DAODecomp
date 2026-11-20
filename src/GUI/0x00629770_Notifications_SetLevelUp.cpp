namespace std {
template<class T> struct vector {
    int pad[4];
    bool empty();
    void push_back(const T& value);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* Back();
    T* At(unsigned int index);
};
}

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    template<class T> int VectorIndexOf(T* value);
    template<class T> void VectorRemoveValue(T value);
};

class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

class AlertType {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void SetType(int type);
};

class Alert {
public:
    int pad0[0x58 / 4];
    AlertType type;     // +0x58
    int pad1[(0x68 - 0x58 - 4) / 4];
    AlertType type2;    // +0x68
};

class AlertPool {
public:
    Alert* NewAlert();
};

class NotifList {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();
    virtual void Refresh();
    std::vector<Alert*>* GetAddress_0xC();
};

class Notifications {
public:
    int pad0[0x58 / 4];
    std::vector<unsigned int> ids;  // +0x58
    NotifList alerts;   // +0x68
    int pad1[(0xA0 - 0x6C) / 4];
    AlertPool pool;     // +0xA0
    int FindByType(int type);
    void RemoveByType(int type);
    void SetLevelUp(unsigned int id, Alert* p);
};

// FUNCTION: 0x00629770
void Notifications::SetLevelUp(unsigned int id, Alert* p)
{
    if ((char)p != 0) {
        std::vector<unsigned int>* pids = &ids;
        if (((Core*)pids)->VectorIndexOf(&id) == -1) {
            pids->push_back(id);
        }
        if (FindByType(4) == -1) {
            Alert* __restrict a = pool.NewAlert();
            p = a;
            a->type.SetType(4);
            unsigned int v = *((ECBase::ECDynArray<unsigned int>*)pids)->Back();
            a->type2.SetType(v);
            alerts.GetAddress_0xC()->push_back(p);
            alerts.Refresh();
        }
    }
    else {
        ((Core*)&ids)->VectorRemoveValue<void*>(&id);
        if (!((std::vector<void*>*)&ids)->empty()) {
            int index = FindByType(4);
            if (index != -1) {
                unsigned int v = *((ECBase::ECDynArray<unsigned int>*)&ids)->Back();
                Alert* a = *((ECBase::ECDynArray<Alert*>*)alerts.GetAddress_0xC())->At(index);
                a->type2.SetType(v);
            }
        }
        else {
            RemoveByType(4);
        }
    }
}
