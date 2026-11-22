#include "AlertPool.h"  // verified class header (tools/adopt.py)
inline Alert** ECBase::ECDynArray<Alert*>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}

namespace ECBase {
template<> class ECDynArray<unsigned int> {
public:
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    static unsigned int s_default;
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
        pool.Release(reinterpret_cast<void**>(alerts.GetAddress_0xC()->At(index)));
        reinterpret_cast<ECBase::ECDynArray<unsigned int>*>(alerts.GetAddress_0xC())->RemoveAt(index);
        alerts.Refresh();
    }
}
