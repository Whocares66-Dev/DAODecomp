class Alert;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
    void RemoveAt(unsigned int index);
};
}

class NotifList {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();
    virtual void Refresh();
    ECBase::ECDynArray<Alert*>* GetAddress_0xC();
};

class AlertPool {
public:
    void Release(Alert** alert);
};

class Notifications {
public:
    int pad0[0x68 / 4];
    NotifList alerts;   // +0x68
    int pad1[(0xA0 - 0x68 - sizeof(NotifList)) / 4];
    AlertPool pool;     // +0xA0
    int FindByType(int type);
    void RemoveByType(int type);
};

// FUNCTION: 0x00628970
void Notifications::RemoveByType(int type)
{
    unsigned int index = FindByType(type);
    if (index != 0xffffffff) {
        pool.Release(alerts.GetAddress_0xC()->At(index));
        alerts.GetAddress_0xC()->RemoveAt(index);
        alerts.Refresh();
    }
}
