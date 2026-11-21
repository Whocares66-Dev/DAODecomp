// Candidate for 0x00629E50 Notifications::HideUberAlert.

class Alert;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const { if (first == 0) return 0; return last - first; }
    void RemoveAt(unsigned int index);
};
}

namespace SmartData {
class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void Refresh();
    int Get();
    void* GetAddress_0xC();
    int unk;
};
}

class Alert {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int flag);
    int pad0[(0x58 - 4) / 4];
    SmartData::Attribute attr58;
    int pad1[(0x68 - 0x60) / 4];
    SmartData::Attribute attr68;
    int pad2[(0xA0 - 0x70) / 4];
    SmartData::Attribute attrA0;
    int pad3[(0xC8 - 0xA8) / 4];
    SmartData::Attribute attrC8;
    int pad4[(0x160 - 0xD0) / 4];
    SmartData::Attribute attr160;
};

class Journal {
public:
    bool IsInCompletedPlots(void* resref);
};

class CClientExoApp {
public:
    Journal* GetJournal();
};
extern CClientExoApp* g_clientExoApp;

void _invalid_parameter_noinfo();

class Notifications {
public:
    int pad0[0x84 / 4];
    SmartData::Attribute uberAlerts;   // +0x84
    void AddJournalAlert(unsigned int plot, unsigned int text, bool flag, unsigned int count);
    void AddCodexAlert(unsigned int entry, unsigned int flag);
    void AddAbilityAlert(unsigned int a, unsigned int abilityId, unsigned int flag);
    void HideUberAlert();
};

// FUNCTION: 0x00629E50
void Notifications::HideUberAlert()
{
    ECBase::ECDynArray<unsigned int>* p = (ECBase::ECDynArray<unsigned int>*)uberAlerts.GetAddress_0xC();
    unsigned int n = 0;
    if (p->size() != 0) {
        ECBase::ECDynArray<unsigned int>* d = (ECBase::ECDynArray<unsigned int>*)uberAlerts.GetAddress_0xC();
        Alert** pp;
        if (d->first == 0 || (n = ((int)d->last - (int)d->first) >> 2) == 0) {
            pp = (Alert**)&ECBase::ECDynArray<Alert*>::s_default;
        } else {
            if (!(n > 0)) {
                _invalid_parameter_noinfo();
            }
            pp = (Alert**)d->first;
        }
        Alert* a = *pp;
        if (a != 0) {
            switch (a->attr58.Get()) {
            case 1: {
                bool flag = false;
                Journal* j = g_clientExoApp->GetJournal();
                if (j != 0) {
                    flag = j->IsInCompletedPlots(a->attrA0.GetAddress_0xC());
                }
                AddJournalAlert((unsigned int)a->attrA0.GetAddress_0xC(),
                                (unsigned int)a->attrC8.GetAddress_0xC(), flag, 1);
                break;
            }
            case 2:
                AddCodexAlert((unsigned int)a->attrA0.GetAddress_0xC(), 1);
                break;
            case 7:
                AddAbilityAlert((unsigned int)a->attr68.Get(), (unsigned int)a->attr160.Get(), 1);
                break;
            }
            a->vf4(1);
        }
        d->RemoveAt(0);
        uberAlerts.Refresh();
        return;
    }
}


