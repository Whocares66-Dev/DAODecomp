#include <stddef.h>
#include "ECBase/ECString.h"
void __cdecl operator delete(void*) throw();
namespace GUI { class GUILogin { public: void HandleLoginState(int); }; }
class IGUISystem { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void ReturnFalse_4_34(int); virtual void vf38(); virtual void vf3c(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c(); virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c(); virtual GUI::GUILogin* ReturnZero_4(int);
};
class CClientExoApp { public: char pad0[0x158]; IGUISystem* guiSystem; };
extern CClientExoApp* g_clientExoApp;
namespace Fesl { class FeslDate { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); unsigned char month,day; short year; FeslDate(); ~FeslDate() {} int SetDate(int,int,short); void FeslDate_reset(); }; }
struct FUN_004313C0_Fields { char a[0x148]; Fesl::FeslDate date; char b[0x1f0]; FUN_004313C0_Fields(const char*,const char*,const Fesl::FeslDate*,const char*,const char*,const char*,char,char); ~FUN_004313C0_Fields(); };
class FeslTextOwner { public: void SetText(const char*); };
void* FUN_0041E260();
typedef void (__thiscall *CreateAccountCallback)(void*, FUN_004313C0_Fields*, bool);
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:
 virtual void* FindMember(unsigned int);
 virtual ~Attribute();
 virtual int HasMember(unsigned int);
 virtual void AddMember(unsigned int, void*);
 virtual void RemoveMember(unsigned int);
 virtual unsigned char SetMemberName(void*, unsigned int);
 virtual unsigned int GetMemberId(void*);
 virtual void* GetMemberName(unsigned int);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void SetFromText(void*);
 virtual void* GetTextInto(void*);
 virtual void* GetText(void*);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void*);
 virtual int GetMemberCount();
 virtual void* CreateMemberIterator();
 virtual void vf48();
 virtual void* GetOwner();
 virtual void RefreshData();
 virtual void vf54(const ECBase::ECString&);
};
}
class OnlineFeatures { public: char pad0[0xa4]; SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrA4; char padA8[0xdc-0xa8]; bool unkDC; char padDD[0x6b94-0xdd]; ECBase::ECString strA; bool SelectProfileForAccount(); bool CreateAccount(ECBase::ECString,ECBase::ECString,int,char,int,ECBase::ECString,ECBase::ECString,int,int); };
// FUNCTION: 0x0048BD00
bool OnlineFeatures::CreateAccount(ECBase::ECString a, ECBase::ECString b, int day, char month, int year,
                                   ECBase::ECString c, ECBase::ECString d, int flag1, int flag2)
{
    if (!unkDC) {
        IGUISystem* gui;
        if (g_clientExoApp && (gui = g_clientExoApp->guiSystem)) {
            GUI::GUILogin* login = gui->ReturnZero_4(0x27);
            if (login) login->HandleLoginState(7);
        }
        return false;
    }

    Fesl::FeslDate date;
    int m = month;
    int dday = day;
    int y = year;
    date.SetDate(m, dday, (short)y);
    strA = a;
    attrA4.vf54(strA);

    FUN_004313C0_Fields fields(a.ToNarrow().c_str(), b.ToNarrow().c_str(),
                               &date, "", c.ToNarrow().c_str(), "",
                               (char)flag1, (char)flag2);
    ((FeslTextOwner*)&fields)->SetText(d.ToNarrow().c_str());

    IGUISystem* gui;
    if (g_clientExoApp && (gui = g_clientExoApp->guiSystem))
        gui->ReturnFalse_4_34(0x31);
    SelectProfileForAccount();
    if (FUN_0041E260()) {
        void* connection = FUN_0041E260();
        (*(CreateAccountCallback*)(*(char**)connection + 0x34))(connection, &fields, true);
    }
    return false;
}

