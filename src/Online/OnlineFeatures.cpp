#include "ECBase/ECDynArray.h"
namespace ECResMan { class ErfSource; }
template<> inline ECBase::ECDynArray<unsigned int>::~ECDynArray() {}
template<> inline ECBase::ECDynArray<int>::~ECDynArray() throw() {}
template<> inline ECBase::ECDynArray<ECResMan::ErfSource*>::~ECDynArray() throw() {}
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "ContentManager.h"
#include "LockerManager.h"
#include "LockerUploadRequest.h"
#include "HttpManager.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUILogin.h"
#include "GUI/GUIScene.h"
#include "GameModeController.h"
#include "EclipseGame.h"
#include "AddInsManager.h"
#include "ModuleResourceManager.h"
#include "C2DASource.h"
#include "CRules.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "SoundManager.h"
#include "Fesl/Allocator.h"
#include "Fesl/FeslDate.h"
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/Aliases.h"
#include "ECResMan/ErfSource.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "LocString.h"
#include "PopupData.h"
#include "Stub.h"
#include "ReConnectMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include <algorithm>
#include <intrin.h>
#include <new>
#include <psapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;
extern CRules* g_rules;
extern AddInsManager g_addInsManager;
extern ECBase::ECString g_emptyString;
extern const char* g_localeCodes[];
extern int DAT_00AF0440;
extern int DAT_00AF0454;

void* FUN_0041E250();
void* FUN_0041E260();
void FUN_00427E20();
void FUN_0042EBD0();

namespace DirtySDK {
void LockerApiAbort(int p);
}

namespace DateTimeLocalization {
void __cdecl FormatDate(unsigned __int64 time, void* outString);
}

// Explicit out-of-line specializations proven in the exe.
template<> void* ECBase::ECDynArray<OnlineFeatures::Achievement>::At(unsigned int n);
template<> void* ECBase::ECDynArray<int>::At(unsigned int n);
template<> void* ECBase::ECDynArray<AddInRecord>::At(unsigned int n);
template<> void std::vector<OnlineFeatures::Achievement>::resize(unsigned int);
namespace std {
template<> void vector<unsigned int>::push_back(const unsigned int& value);
template<> void vector<int>::push_back(const int& value);
template<> void vector<OnlineRec84>::push_back(const OnlineRec84& value);
template<> void vector<OnlineFeatures::Achievement*>::push_back(OnlineFeatures::Achievement* const& value);
template<> ECBase::ECString& map<unsigned int, ECBase::ECString>::operator[](const unsigned int& key);
template<> void vector<unsigned int>::_Tidy();
template<> void vector<int>::_Tidy() throw();
template<> void vector<ECResMan::ErfSource*>::_Tidy() throw();
template<> void vector<OnlineRec84>::_Tidy() throw();
template<> void vector<DADM::ContentEntry*>::_Tidy();
template<> void vector<DADM::MessageEntry*>::_Tidy();
template<> void vector<DADM::OfferEntry*>::_Tidy();
template<> vector<Online::DatedRecord>::~vector();
template<> vector<OnlineFeatures::Achievement>::~vector();
template<> deque<unsigned int>::~deque();
}
template<> inline ECBase::ECDynArray<OnlineRec84>::~ECDynArray() throw() {}
template<> inline ECBase::ECDynArray<Online::DatedRecord>::~ECDynArray() {}
template<> inline ECBase::ECDynArray<OnlineFeatures::Achievement>::~ECDynArray() {}
template<> inline ECBase::ECDynArray<DADM::ContentEntry*>::~ECDynArray() {}
template<> inline ECBase::ECDynArray<DADM::MessageEntry*>::~ECDynArray() {}
template<> inline ECBase::ECDynArray<DADM::OfferEntry*>::~ECDynArray() {}
template<> ECBase::ECDynArray<unsigned int>::ECDynArray(const ECBase::ECDynArray<unsigned int>&);
template<> ECBase::ECDynArray<int>::ECDynArray(const ECBase::ECDynArray<int>&);
template<> ECBase::ECDynArray<ECResMan::ErfSource*>::ECDynArray(const ECBase::ECDynArray<ECResMan::ErfSource*>&);
template<> ECBase::ECDynArray<OnlineRec84>::ECDynArray(const ECBase::ECDynArray<OnlineRec84>&);
template<> ECBase::ECDynArray<Online::DatedRecord>::ECDynArray(const ECBase::ECDynArray<Online::DatedRecord>&);
template<> ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray(const ECBase::ECDynArray<OnlineFeatures::Achievement>&);

namespace {

// Fesl service interfaces used through virtual slots in OnlineFeatures.
class FeslConnectTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void* arg);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void BeginAccountCreation();
    virtual void vf3C();
    virtual void vf40();
    virtual void AcceptTermsOfService(bool accepted);
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(void* out);
    virtual void vf58();
    virtual void vf5C();
    virtual void Log(int level, const char* msg);
    virtual void vf64();
    virtual const char* GetToken();
};

class FeslRecordTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual __int64 vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void* bytes, unsigned int count);
    virtual unsigned int vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual FeslRecordTarget* vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual FeslRecordTarget* vf3C();
    virtual FeslRecordTarget* vf40();
    virtual void vf44();
    virtual FeslRecordTarget* vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(void* flags, void* data, int count);
};

struct FeslRecordLocal {
    FeslRecordLocal();
    __int64 value;
    int flag;
};

class FeslTextInit {
public:
    char buf[0x40];
    FeslTextInit(char* s);
};

class FeslPersonaOut {
public:
    int pad0[3];
    ~FeslPersonaOut();
};

class FeslPersonaSource {
public:
    virtual void vf00();
    virtual char* vf04(int a, int b, int c, int d);
};

class FeslTosResponse {
public:
    char pad0[0xC];
    char* body;
    unsigned char FUN_0041FDE0(const char* name, char* out, int size);
};

class FeslAwardObject {
public:
    virtual void vf00();
    virtual void* GetName();
};

class FeslOptionTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(unsigned char v);
};

static __forceinline void ReportLoginError(int* codeBits, OnlineFeatures* self)
{
    int error = reinterpret_cast<int>(codeBits);
    if (g_clientExoApp != 0) {
        IGUISystem* gs = g_clientExoApp->guiSystem;
        if (gs != 0) {
            GUI::GUILogin* login = static_cast<GUI::GUILogin*>(gs->Scene(0x27));
            if (login != 0) {
                login->ShowErrorResult(error, 0, 0);
            }
        }
    }
    ECBase::ECString text = self->GetFeslErrorText(error, 0, 0);
}

static __forceinline OnlineFeatures::Achievement* AchievementAtInline(
    ECBase::ECDynArray<OnlineFeatures::Achievement>& arr, unsigned int i)
{
    if (!arr.RawFirst() || !(i < arr.InlineSize()))
        return &ECBase::ECDynArray<OnlineFeatures::Achievement>::s_default;
    OnlineFeatures::Achievement* volatile* p = &arr.RawFirstRef();
    return &(*p)[i];
}

static __forceinline OnlineFeatures::Achievement& AchievementAtBarrier(
    ECBase::ECDynArray<OnlineFeatures::Achievement>& arr, const unsigned int& i)
{
    if (!arr.RawFirst() || i >= arr.InlineSize())
        return ECBase::ECDynArray<OnlineFeatures::Achievement>::s_default;
    _ReadWriteBarrier();
    return arr.RawFirst()[i];
}

static __forceinline AddInRecord& UncheckedRecord(ECBase::ECDynArray<AddInRecord>& arr, unsigned int i)
{
    if (!arr.RawFirst() || i >= arr.InlineSize())
        return ECBase::ECDynArray<AddInRecord>::s_default;
    AddInRecord* volatile* p = &arr.RawFirstRef();
    return (*p)[i];
}

class ProfileFieldText {
public:
    __forceinline ProfileFieldText(const wchar_t* value) {
        get().ECString::ECString(value);
    }
    __forceinline ~ProfileFieldText() throw() {
        get().~ECString();
    }
    __forceinline ECBase::ECString& get() {
        return *reinterpret_cast<ECBase::ECString*>(storage);
    }
private:
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
};

class WriteStringField {
public:
    ProfileFieldText text;
    __forceinline WriteStringField(Gff4::BlockRef& block, unsigned int id)
        : text(L"") {
        block.SetStringById(id, &text.get());
    }
};

class WriteEmptyFields {
public:
    __forceinline WriteEmptyFields(Gff4::BlockRef& rec)
        : field(WriteFirst(rec), 0x65fa) {}
private:
    WriteStringField field;
    __forceinline Gff4::BlockRef& WriteFirst(Gff4::BlockRef& rec) {
        field.WriteStringField::WriteStringField(rec, 0x65f9);
        field.~WriteStringField();
        return rec;
    }
};

}  // namespace

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<OnlineFeatures, ReConnectMessage,
    &OnlineFeatures::HandleMessage> ReConnectHandler;

static __forceinline ReConnectHandler* ConstructReConnectHandler(
    void* storage, bool (OnlineFeatures::*fn)(const ReConnectMessage&))
{
    ReConnectHandler* h = new (storage) ReConnectHandler();
    typedef bool (OnlineFeatures::*Callback)(const ReConnectMessage&);
    *reinterpret_cast<Callback*>(&h->handlerFn) = fn;
    return h;
}

// FUNCTION: 0x00474500
DAO_IMPLEMENT_CLASS_INFO(OnlineFeatures, SmartData::SmartObject::StaticClassInfo())

// FUNCTION: 0x004746C0
void OnlineFeatures::BeginConnect()
{
    if (unkDC == 0 && unkE4 == 1) {
        FeslConnectTarget* target = (FeslConnectTarget*)FUN_0041E260();
        if (target != 0) {
            void* arg = p6EE8;
            unkE8 = unkE8 + 1;
            unkE4 = 0;
            target->vf18(arg);
        }
    }
}

// FUNCTION: 0x00474700
void OnlineFeatures::BeginAccountCreationFlow()
{
    FeslConnectTarget* target = (FeslConnectTarget*)FUN_0041E260();
    target->BeginAccountCreation();
}

// FUNCTION: 0x00474770
unsigned char OnlineFeatures::SendOnlineRecords(void* data, int count)
{
    if (count > 0) {
        if (FUN_0041E250() != 0) {
            if (unkDE == 0) {
                FeslRecordTarget* t = (FeslRecordTarget*)FUN_0041E250();
                FeslRecordTarget* r = t->vf3C();
                if (r != 0) {
                    r->vf54(0, data, count);
                    return 1;
                }
            } else {
                FeslRecordTarget* t = (FeslRecordTarget*)FUN_0041E250();
                FeslRecordTarget* r = t->vf48();
                if (r != 0) {
                    FeslRecordTarget* s = r->vf28();
                    if (s != 0) {
                        FeslRecordLocal local[1];
                        FeslRecordTarget* t2 = (FeslRecordTarget*)FUN_0041E250();
                        FeslRecordTarget* r2 = t2->vf48();
                        FeslRecordTarget* s2 = r2->vf28();
                        local[0].value = s2->vf08();
                        local[0].flag = 1;
                        FeslRecordTarget* t3 = (FeslRecordTarget*)FUN_0041E250();
                        FeslRecordTarget* r3 = t3->vf3C();
                        r3->vf54(&local, data, count);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00474870
void OnlineFeatures::SetPrcRebootFlag(unsigned char connecting)
{
    if (connecting == 0 && g_clientExoApp != 0) {
        IGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            gui->CloseScene(0x31);
        }
    }
    unkED = connecting;
}

// FUNCTION: 0x004748B0
void OnlineFeatures::OnAuthNotReady()
{
    unkDC = 0;
    unkE6 = 0;
    attr94.Set(false);
    unkE8 = 0;
    attr64.Set(false);
    attr74.Set(false);
    attr84.Set(false);
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get() != 0) {
            ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x8fc, 0x2e, L"No auth ready.");
        }
    }
}

// FUNCTION: 0x00474940
void OnlineFeatures::AcceptTermsOfService(bool termsAccepted)
{
    if (unkDC == 0) {
        if (g_clientExoApp != 0) {
            IGUISystem* gui = g_clientExoApp->guiSystem;
            if (gui != 0) {
                GUI::GUILogin* login = static_cast<GUI::GUILogin*>(gui->Scene(0x27));
                if (login != 0) {
                    login->HandleLoginState(7);
                    return;
                }
            }
        }
    } else {
        if (FUN_0041E260() != 0) {
            FeslConnectTarget* target = (FeslConnectTarget*)FUN_0041E260();
            return target->AcceptTermsOfService(termsAccepted);
        }
    }
}

// FUNCTION: 0x004749A0
void OnlineFeatures::OnStoreAvailable()
{
    unkDE = 1;
}

// FUNCTION: 0x004749B0
void OnlineFeatures::OnAccountCreated(int a)
{
    if (g_clientExoApp != 0) {
        IGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            gui->CloseScene(0x31);
            GUI::GUILogin* login = static_cast<GUI::GUILogin*>(g_clientExoApp->guiSystem->Scene(0x27));
            if (login != 0) {
                login->StoreAccountCreationDetails();
            }
        }
    }
}

// FUNCTION: 0x004749F0
void OnlineFeatures::OnPersonaNameSuggested(void* a, void* b)
{
    FeslPersonaSource* src = (FeslPersonaSource*)a;
    FeslTextInit text(src->vf04(0, 1, 0, 0));
    FeslPersonaOut out;
    FeslConnectTarget* mgr = (FeslConnectTarget*)FUN_0041E260();
    mgr->vf54(&out);
}

// FUNCTION: 0x00474A90
OnlineFeatures::Achievement::Achievement(const OnlineFeatures::Achievement& src)
    : str00(src.str00), str1C(src.str1C), unk38(src.unk38), unk3C(src.unk3C), unk40(src.unk40),
      unk44(src.unk44), str48(src.str48), str64(src.str64), str80(src.str80), str9C(src.str9C),
      strB8(src.strB8), strD4(src.strD4), strF0(src.strF0), unk10C(src.unk10C), unk10D(src.unk10D),
      unk10E(src.unk10E), unk10F(src.unk10F), unk110(src.unk110), unk114(src.unk114),
      unk118(src.unk118), unk11C(src.unk11C), unk120(src.unk120)
{
}

// FUNCTION: 0x00474C10
ECBase::ECDynArray<unsigned int>* OnlineFeatures::GetAchievementList()
{
    return &vec6F00;
}

// FUNCTION: 0x00474C20
bool OnlineFeatures::CanShowOnlineScreen(int scene)
{
    if (g_clientExoApp != 0) {
        GameModeController* gmc = g_clientExoApp->gameModeController;
        if (gmc != 0) {
            int mode = gmc->currentMode;
            switch (scene) {
            case 0x27:
            case 0x32:
            case 0x33:
            case 0x35:
                if (mode == 1 || mode == 2 || mode == 4 || mode == 5 || mode == 9 || mode == 10) {
                    return false;
                }
                break;
            case 0x37:
                if (mode == 4) return false;
                if (mode == 5) return false;
                if (mode == 9) return false;
                if (mode == 10) return false;
                if (mode == 3) return false;
                {
                    IGUISystem* gs = g_clientExoApp->guiSystem;
                    if (gs != 0) {
                        GUI::GUIScene* o = gs->Scene(0x37);
                        if (o != 0 && o->shown) {
                            return false;
                        }
                    }
                }
                break;
            }
        }
    }
    return true;
}

// FUNCTION: 0x00474CE0
ECBase::ECString OnlineFeatures::GetOnlineToken()
{
    ECBase::ECString tok(L"");
    if (unkDD == 0) {
        return g_emptyString;
    }
    FeslConnectTarget* p = (FeslConnectTarget*)FUN_0041E260();
    tok = ECBase::ECString(p->GetToken());
    return tok;
}

// FUNCTION: 0x00474DD0
void OnlineFeatures::ApplyAddInChanges(int unused)
{
    EclipseGame* game = EclipseGame::Get();
    AddInsManager* mgr = game->GetAddInManager();
    mgr->ApplyChanges();
}

// FUNCTION: 0x00475A60
void OnlineFeatures::SaveTermsOfService(void* text)
{
    ECBase::ECString full = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"OPTIONS")) + L"TOS.txt";
    ECFileAccess::FileAccess* file = new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(full), DAT_00AF0440, DAT_00AF0454, 2);
    if (file != 0) {
        if (file->handle != INVALID_HANDLE_VALUE) {
            ECBase::ECString data((const char*)text);
            file->Write(text, data.size(), 1);
        }
        delete file;
    }
}

// FUNCTION: 0x00477E60
void OnlineFeatures::OnClientError(int code, int a, int b)
{
    if (a != 0) {
        ECBase::ECString msg = GetFeslErrorText(a, 0, 0);
    }
}

// FUNCTION: 0x00477F10
void OnlineFeatures::SetCurrentAccountName(const ECBase::ECString& name)
{
    str6BE8 = name;
    if (name.size() != 0) {
        accountName2 = name;
    }
}

// FUNCTION: 0x00478AA0
void OnlineFeatures::Disconnect()
{
    if (unkDC != 0) {
        FeslConnectTarget* target = (FeslConnectTarget*)FUN_0041E260();
        if (target != 0) {
            target->Log(5, "Disconnect");
        }
        SetCurrentAccountName(g_emptyString);
    }
}

// FUNCTION: 0x00478AE0
void OnlineFeatures::OnTermsOfServiceDownloaded(void* response, int a)
{
    char local_24[32];
    if (response != 0) {
        if (((Stub*)response)->GetDword_0x20() == 0) {
            FeslTosResponse* volatile local_28;
            unsigned char cVar2 = ((FeslTosResponse*)response)->FUN_0041FDE0("version", local_24, (local_28 = (FeslTosResponse*)response, 0x20));
            if (cVar2 == 0) {
                local_24[0] = 0;
            }
            char* pcVar4 = local_28->body;
            char* pcVar1 = pcVar4 + 1;
            char c;
            do {
                c = *pcVar4;
                pcVar4 = pcVar4 + 1;
            } while (c != 0);
            int len = (int)pcVar4 - (int)pcVar1;
            char* text = (char*)::operator new(len + 1);
            local_28->FUN_0041FDE0("tos", text, len);
            text[len] = 0;
            GUI::GUILogin* login = static_cast<GUI::GUILogin*>(g_clientExoApp->guiSystem->Scene(0x27));
            if (login != 0) {
                login->SetTOSText(text);
                SaveTermsOfService(text);
            }
            if (text != 0) {
                ::operator delete(text);
            }
        }
    }
}

// FUNCTION: 0x00478BB0
void OnlineFeatures::SaveLogin()
{
    CClientOptions* opts = g_ClientOptions;
    if (opts != 0) {
        if (!opts->attr230.Get() && !opts->attr240.Get()) {
            opts->attr208.Set(L"");
        }
        else {
            opts->attr208.Set(str6BE8);
        }
        opts->SaveToDragonAgeIni();
    }
}

// FUNCTION: 0x00478C70
void OnlineFeatures::LoadSavedLogin()
{
    if (g_ClientOptions != 0) {
        ECBase::ECString name(*g_ClientOptions->attr208.GetValueAddress());
        SetCurrentAccountName(name);
    }
}

// FUNCTION: 0x00478D00
void OnlineFeatures::OnTermsOfServiceError(int code)
{
    ECBase::ECString errorText = GetFeslErrorText(code, 0, 0);
    ECBase::ECString copy(*LocString(0x5b691).GetText());
    if (g_clientExoApp != 0) {
        IGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            GUI::GUILogin* login = static_cast<GUI::GUILogin*>(gui->Scene(0x27));
            if (login != 0) {
                login->ShowErrorResult(code, 0, 0);
            }
        }
    }
}

// FUNCTION: 0x00478DF0
void OnlineFeatures::OnLoginError(int code)
{
    ReportLoginError(reinterpret_cast<int*>(code), this);
}

// FUNCTION: 0x00478F70
void OnlineFeatures::OnAwardRemoved(void* award, int errorCode)
{
    char buf[256];
    if (errorCode == 0) {
        void* name = ((FeslAwardObject*)award)->GetName();
        sprintf(buf, "Award %s Removed.", name);
    } else {
        void* name = ((FeslAwardObject*)award)->GetName();
        sprintf(buf, "Error %d trying to remove award %s", errorCode, name);
        ECBase::ECString text = GetFeslErrorText(errorCode, 0, 0);
    }
}

// FUNCTION: 0x00479010
void OnlineFeatures::LogError(int code, int arg1, int arg2)
{
    ECBase::ECString text = GetFeslErrorText(code, arg1, (void*)arg2);
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get() != 0) {
            ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0xeb1, 0x2e, L"Plasma: %s", text.c_str());
        }
    }
}

// FUNCTION: 0x004790D0
void OnlineFeatures::HandleContentInstallerComplete(void* uid, int error)
{
    if (error != 0) {
        ECBase::ECString msg;
        ECBase::ECString* u = static_cast<ECBase::ECString*>(uid);
        ECBase::ECString::Format(&msg, L"OnlineFeatures::HandleContentInstallerComplete() Error! UID:[%ls] Error:[%d]", u->c_str(), error);
        bool bVar1 = Stub::ReturnFalse();
        if (!bVar1) {
            void* eng = EngineServices::Get();
            if (eng != 0) {
                ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x1c5f, 0x2e, msg.c_str());
            }
        }
    }
}

// FUNCTION: 0x004791B0
const char* OnlineFeatures::GetLocaleLanguageCode()
{
    ECBase::ECString s(*g_ClientOptions->attr118.GetValueAddress());
    s = s.ToUpperAscii();
    if (s == "EN-US") return g_localeCodes[0];
    if (s == "FR-FR") return g_localeCodes[8];
    if (s == "DE-DE") return g_localeCodes[9];
    if (s == "PL-PL") return g_localeCodes[16];
    if (s == "RU-RU") return g_localeCodes[19];
    if (s == "IT-IT") return g_localeCodes[12];
    if (s == "ES-ES") return g_localeCodes[20];
    if (s == "HU-HU") return g_localeCodes[11];
    if (s == "CS-CZ") return g_localeCodes[4];
    return g_localeCodes[0];
}

// FUNCTION: 0x004794B0
void OnlineFeatures::BeginReconnect()
{
    if (g_ClientOptions != 0) {
        SmartData::Attribute<bool>* sub = &g_ClientOptions->attr250;
        if (sub->Get() != true) {
            sub->Set(true);
            SaveLogin();
        }
    }
    if (unkDC == 0 && unkE8 == 0) {
        unkE8 = 1;
        unkE4 = 1;
        BeginConnect();
        if (dadm.unk20 == 0) {
            dadm.RequestOfferReset();
            dadm.unk20 = 1;
        }
    }
}

// FUNCTION: 0x00479530
void OnlineFeatures::ClearSavedLogin()
{
    if (unkE8 == 0 && unkE4 == 0) {
        {
            ECBase::ECString name(L"");
            g_ClientOptions->attr208.Set(name);
        }
        {
            ECBase::ECString empty(g_emptyString);
            SetCurrentAccountName(empty);
        }
    }
}

// FUNCTION: 0x00479610
bool OnlineFeatures::HandleMessage_ReConnectMessage(void* message)
{
    BeginReconnect();
    return true;
}

// FUNCTION: 0x00479620
void OnlineFeatures::ApplyOnlineOptions()
{
    CClientOptions* opts = g_ClientOptions;
    if (opts != 0) {
        dadm.unk15a = opts->autoDownloadOffers.Get();
        dadm.unk160 = 1;
        dadm.unk15c = opts->autoDownloadOldEntitlements.Get();
        dadm.unk160 = 1;
        dadm.unk15e = opts->installPromptInGame.Get();
        dadm.unk160 = 1;
    }
    FeslRecordTarget* o = (FeslRecordTarget*)FUN_0041E250();
    FeslOptionTarget* in = (FeslOptionTarget*)o->vf40();
    in->vf08(opts->attr260.Get());
    SaveLogin();
    BeginReconnect();
}

// FUNCTION: 0x00479AD0
void OnlineFeatures::RegisterHandler_ReConnectMessage()
{
    ReConnectHandler* handler = (ReConnectHandler*)::operator new(0x10);
    if (handler) {
        handler = ConstructReConnectHandler(handler, &OnlineFeatures::HandleMessage);
    } else {
        handler = 0;
    }
    if ((ReConnectMessage::GetType::s_guard & 1) == 0) {
        ReConnectMessage::GetType::s_guard = ReConnectMessage::GetType::s_guard | 1;
        ReConnectMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ReConnectMessage::s_classInfo, (unsigned int)handler);
}

// FUNCTION: 0x0047A260
void OnlineFeatures::ClearAchievementStatus(int index)
{
    if (index >= 0) {
        if (index < (int)vec6EF0.InlineSize()) {
            Achievement* p = static_cast<Achievement*>(vec6EF0.At(index));
            p->unk10F = 0;
        }
    }
}

// FUNCTION: 0x0047A2B0
void OnlineFeatures::ResetAchievements()
{
    if (FUN_0041E250() != 0) {
        FeslRecordTarget* s = (FeslRecordTarget*)FUN_0041E250();
        if (s->vf3C() != 0) {
            FeslRecordTarget* t = ((FeslRecordTarget*)FUN_0041E250())->vf3C();
            t->vf10();
        }
    }
    int zero = 0;
    for (unsigned int n = 0; n < vec6EF0.InlineSize(); ++n) {
        Achievement* e = AchievementAtInline(vec6EF0, n);
        e->unk10F = (unsigned char)zero;
        e = AchievementAtInline(vec6EF0, n);
        e->unk10E = (unsigned char)zero;
        e = AchievementAtInline(vec6EF0, n);
        e->unk10C = (unsigned char)zero;
        e = AchievementAtInline(vec6EF0, n);
        e->unk114 = zero;
        e = AchievementAtInline(vec6EF0, n);
        e->strD4.Assign(L"");
    }
}

// FUNCTION: 0x0047A480
void OnlineFeatures::SetSaveLoginOptionAndSave()
{
    if (g_ClientOptions != 0) {
        g_ClientOptions->attr240.Set(true);
        if (EclipseGame::Get() != 0) {
            EclipseGame* game = EclipseGame::Get();
            OnlineFeatures* of = game->GetOnlineFeatures();
            of->SaveLogin();
        }
    }
}

// FUNCTION: 0x0047A4C0
void OnlineFeatures::OnDisconnected(int errorCode)
{
    unkDC = 0;
    unkE6 = 0;
    attr94.Set(false);
    attr64.Set(false);
    attr74.Set(false);
    attr84.Set(false);
    if ((int)unkE8 > 0 && (int)unkE8 < 0x14) {
        unkE4 = 1;
        BeginReconnect();
        return;
    }
    if (g_clientExoApp != 0) {
        IGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0 && attrCC.Get() == true) {
            GUI::GUILogin* login = static_cast<GUI::GUILogin*>(gui->Scene(0x27));
            if (login != 0) {
                login->ShowErrorResult(errorCode, 0, 0);
            }
        }
    }
    unkE8 = 0;
    if (!Stub::ReturnFalse() && EngineServices::Get()) {
        ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x920, 0x2e, L"Connection failed.");
    }
}

// FUNCTION: 0x0047A5C0
unsigned char OnlineFeatures::HasAchievementByIndex(unsigned int index)
{
    if (index < vec6EF0.InlineSize()) {
        return static_cast<Achievement*>(vec6EF0.At(index))->unk10C;
    }
    return 0;
}

// FUNCTION: 0x0047A610
unsigned char OnlineFeatures::HasAchievementByName(const ECBase::ECString& name)
{
    for (unsigned i = 0; i < vec6EF0.InlineSize(); ++i) {
        if (vec6EF0[i].str00 == name)
            return vec6EF0[i].unk10C;
    }
    return 0;
}

// FUNCTION: 0x0047BD60
unsigned char OnlineFeatures::AddProfileAccount(Gff4::BlockRef* root, ECBase::ECString* name)
{
    if (root->block != 0) {
        Gff4::BlockRef list;
        Gff4::BlockRef elem;
        root->GetStructListField(&list, 0x6593);
        if (list.block != 0) {
            unsigned int n = list.GetListCount();
            list.ResizeList(n + 1);
            list.GetStructListElement(&elem, list.GetListCount() - 1);
            if (elem.block != 0) {
                elem.SetStringById(0x6594, name);
                str6C58 = *name;
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x0047BDF0
bool OnlineFeatures::RemoveCurrentAccountProfile()
{
    if (file6F10 != 0) {
        Gff4::BlockRef root = file6F10->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef list;
            root.GetStructListField(&list, 0x6593);
            if (list.block != 0) {
                unsigned int index = 0;
                if (index < list.GetListCount()) {
                    do {
                        Gff4::BlockRef elem;
                        list.GetStructListElement(&elem, index);
                        if (elem.block != 0) {
                            ECBase::ECString value = elem.GetStringById(0x6594, ECBase::ECString());
                            if (value == str6C58) {
                                list.RemoveListElement(index);
                                str6C58.Assign(L"");
                                return true;
                            }
                        }
                        index = index + 1;
                    } while (index < list.GetListCount());
                }
            }
        }
    }
    str6C58.Assign(L"");
    return false;
}

// FUNCTION: 0x0047BF60
void OnlineFeatures::SaveProfileAddinList(Gff4::BlockRef* root)
{
    if (EclipseGame::Get()) {
        AddInsManager* mgr = EclipseGame::Get()->GetAddInManager();
        Gff4::BlockRef list;
        root->GetStructListField(&list, 0x65f4);
        if (list.block) {
            int count = (int)mgr->InlineSize();
            list.ResizeList(count);
            for (int i = 0; i < count; ++i) {
                Gff4::BlockRef rec;
                list.GetStructListElement(&rec, i);
                if (rec.block) {
                    rec.SetStringById(0x65f6, &UncheckedRecord(*mgr, i).w1c);
                    {
                        WriteEmptyFields fields(rec);
                    }
                    unsigned char a = static_cast<unsigned char>(UncheckedRecord(*mgr, i).field15d);
                    rec.SetUInt8(0x65f8, &a);
                    a = UncheckedRecord(*mgr, i).b174;
                    rec.SetUInt8(0x65f7, &a);
                }
            }
        }
    }
}

// FUNCTION: 0x0047C180
void OnlineFeatures::SaveProfileOfferList(Gff4::BlockRef* root)
{
    if (offerMgr == 0)
        return;
    ECBase::ECDynArray<AddInItem>* offers = offerMgr->GetAddInItems();
    Gff4::BlockRef list;
    root->GetStructListField(&list, 0x65f5);
    if (offers == 0 || list.block == 0)
        return;
    int count = (int)offers->InlineSize();
    list.ResizeList(count);
    for (int index = 0; index < count; ++index) {
        Gff4::BlockRef entry;
        list.GetStructListElement(&entry, index);
        if (entry.block) {
            entry.SetStringById(0x65f6, &static_cast<AddInItem*>(offers->At(index))->w38);
            unsigned char seen = static_cast<AddInItem*>(offers->At(index))->unk1a4;
            entry.SetUInt8(0x65f7, &seen);
        }
    }
}

// FUNCTION: 0x0047C260
bool OnlineFeatures::BindDefaultProfileToAccount(ECBase::ECString* name)
{
    if (file6F10 != 0) {
        Gff4::BlockRef root = file6F10->GetRootRef();
        if (root.block != 0) {
            int version = 0;
            if (EngineServices::GetBuildVersion() != 0) {
                version = (int)((Stub*)EngineServices::GetBuildVersion())->GetDword_0x0();
            }
            root.SetInt32(0x6590, &version);
            root.SetStringById(0x6592, name);
            Gff4::BlockRef list;
            root.GetStructListField(&list, 0x6593);
            if (list.block != 0) {
                unsigned int index = 0;
                if (index < list.GetListCount()) {
                    do {
                        Gff4::BlockRef elem;
                        list.GetStructListElement(&elem, index);
                        if (elem.block != 0) {
                            ECBase::ECString str = elem.GetStringById(0x6594, ECBase::ECString());
                            if (str.EqualsNoCase(L"default")) {
                                EclipseGame* game = EclipseGame::Get();
                                AddInsManager* mgr = game->GetAddInManager();
                                mgr->ApplyChanges();
                                elem.SetStringById(0x6594, name);
                                return true;
                            }
                        }
                        index = index + 1;
                    } while (index < list.GetListCount());
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x0047C410
bool OnlineFeatures::SaveProfile(Gff4::BlockRef* profile, ECBase::ECString* name)
{
    if (profile->block) {
        unsigned value = 0;
        if (EngineServices::GetBuildVersion()) value = (unsigned)((Stub*)EngineServices::GetBuildVersion())->GetDword_0x0();
        profile->SetInt32(0x6590, &value);
        profile->SetStringById(0x6592, name);
        Gff4::BlockRef list;
        profile->GetStructListField(&list, 0x6593);
        if (list.block) {
            for (unsigned i = 0; i < list.GetListCount(); ++i) {
                Gff4::BlockRef item;
                list.GetStructListElement(&item, i);
                if (item.block) {
                    ECBase::ECString str = item.GetStringById(0x6594, ECBase::ECString());
                    if (str == *name) {
                        item.SetStringById(0x6594, name);
                        Gff4::BlockRef data;
                        if (FUN_0041E250() && ((FeslRecordTarget*)FUN_0041E250())->vf3C()) {
                            unsigned n = ((FeslRecordTarget*)FUN_0041E250())->vf3C()->vf1C();
                            unsigned char* bytes = (unsigned char*)::operator new(n);
                            ((FeslRecordTarget*)FUN_0041E250())->vf3C()->vf18(bytes, n);
                            if (n > 0) {
                                item.GetStructFieldRef(&data, 0x6595);
                                if (data.block) {
                                    data.ResizeList(n);
                                    for (unsigned j = 0; j < n; ++j) data.SetListUInt8(j, bytes + j);
                                }
                            }
                            if (bytes) ::operator delete(bytes);
                        }
                        Gff4::BlockRef ach;
                        item.GetStructListField(&ach, 0x6596);
                        if (ach.block) {
                            ach.ResizeList(vec6EF0.InlineSize());
                            for (value = 0;;) {
                                unsigned j = value;
                                if (j >= vec6EF0.InlineSize()) break;
                                ach.GetStructListElement(&data, j);
                                if (data.block) {
                                    data.SetUInt32(0x6597, &value);
                                    value = AchievementAtBarrier(vec6EF0, j).unk10F;
                                    data.SetUInt32(0x6598, &value);
                                    value = AchievementAtBarrier(vec6EF0, j).unk10E;
                                    data.SetUInt32(0x6599, &value);
                                    value = AchievementAtBarrier(vec6EF0, j).unk114;
                                    data.SetUInt32(0x659a, &value);
                                    data.SetStringById(0x659b, &AchievementAtBarrier(vec6EF0, j).strD4);
                                }
                                value = j + 1;
                            }
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

namespace {

class FeslAsyncRequest {
public:
    void FUN_00433700(void* a, OnlineFeatures* self, void (OnlineFeatures::*cb)(void*, int), int b, int timeout);
    void FUN_00433700(void* a, OnlineFeatures* self, void (OnlineFeatures::*cb)(void*, void*), int b, int timeout);
};

class FeslServiceRoot {
public:
    virtual FeslAsyncRequest* vf00();
    virtual FeslServiceRoot* vf04();
    virtual __int64 vf08();
    virtual FeslServiceRoot* vf0C();
    virtual void vf10(void* p, void* a, void* b, int c, int d, int e);
    virtual void vf14(char* buf, unsigned int n);
    virtual void vf18();
    virtual FeslServiceRoot* vf1C();
    virtual Fesl::FeslDateTime* vf20();
    virtual FeslServiceRoot* vf24();
    virtual FeslServiceRoot* vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual FeslServiceRoot* vf3C();
    virtual FeslServiceRoot* vf40();
    virtual void vf44();
    virtual FeslServiceRoot* vf48();
};

class FeslTosService {
public:
    virtual FeslAsyncRequest* vf00();
    virtual FeslTosService* vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c(void* a, const char* b);
};

class FeslAchItem {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual unsigned char v1C();
    virtual Fesl::FeslDateTime* v20();
};

class FeslAchList {
public:
    virtual void v0();
    virtual void v4();
    virtual FeslAchItem* v8(const char*);
};

class FeslAchCategory {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual FeslAchList* vC();
};

class FeslAchManager {
public:
    virtual void v0();
    virtual void v4(void* listener);
    virtual void v8(void* listener);
    virtual void vC();
    virtual void v10();
    virtual void v14(char* buf, unsigned int len);
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void* v24();
    virtual FeslAchCategory* v28(const char*);
};

class FeslAwardCategoryList {
public:
    virtual void vf00();
    virtual int vf04();
    virtual void vf08();
    virtual void* vf0C(int index);
};

class FeslAwardCategoryHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void* vf0C();
};

struct FeslPersonaBuffer {
    char data[0x3f];
    char unk3F;
    int unk40, unk44;
    char unk48;
    void* FUN_00432360(const char*, char, int, int);
    void FUN_004323B0();
    __forceinline FeslPersonaBuffer(const char* text) { FUN_00432360(text, 1, 0, 0); }
    __forceinline ~FeslPersonaBuffer() { FUN_004323B0(); }
};

class FeslPersonaManager {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(const char*); virtual void vf44(); virtual void vf48(); virtual void vf4C(const char*);
    virtual void vf50(const char*, const char*, bool); virtual void vf54(FeslPersonaBuffer*);
    virtual void vf58(void*); virtual void vf5C(); virtual void vf60(int, const char*);
};

class FeslCountryList {
public:
    virtual int GetCount();
    virtual void* GetEntry(int index);
};

class FeslPersonaList {
public:
    virtual int vf00();
    virtual void* vf04(int);
};

class FeslAwardEntry {
public:
    virtual void vf00();
    virtual const char* GetName();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual bool IsOffline();
    virtual int GetValue();
    virtual unsigned char GetCountOf();
};

class FeslAwardList {
public:
    virtual void vf00();
    virtual int GetCount();
    virtual void vf08();
    virtual FeslAwardEntry* GetAt(int);
};

class FeslDefEntry {
public:
    void FUN_00437540(const char* source);
    char value[0x44];
};

class FeslTextOwner {
public:
    void SetText(const char* s);
};

class FeslAchievementSink {
public:
    virtual void vf00(void* list, int count);
};

class FeslCleanupBlob {
public:
    void FUN_004244C0();
};

class FeslShutdownEngine {
public:
    virtual void v00();
    virtual void Release(void* who);
    virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void Log(int level, const char* text);
};

class FeslGameRecordResponse {
public:
    unsigned char FUN_0041FCE0();
};

struct GameRecordHalf {
    int w[16];
};

struct GameRecordBlob {
    char pad[4];
    GameRecordHalf lo;
    GameRecordHalf hi;
    int tail;
    void FUN_004230A0(void* response);
};

static __forceinline void CopyNarrowText(char* dst, const char* src)
{
    char c;
    do {
        c = *src++;
        *dst++ = c;
    } while (c);
}

struct InlineNarrowReturn {
    char storage[sizeof(ECBase::PoolCharString)];
    __forceinline ~InlineNarrowReturn() {
        ECBase::PoolCharString& text = *reinterpret_cast<ECBase::PoolCharString*>(storage);
        if (text.capacity() >= 16) {
            ::operator delete(const_cast<char*>(text.c_str()));
        }
    }
};

struct NoThrowPlace { char c; };

}  // namespace

__forceinline void* operator new(size_t, NoThrowPlace* storage) throw() { return storage; }

namespace {

#pragma warning(push)
#pragma warning(disable: 4291)
struct TelemetryString {
    char storage[sizeof(ECBase::ECString)];
    __forceinline ECBase::ECString* get() const { return reinterpret_cast<ECBase::ECString*>(const_cast<char*>(storage)); }
    __forceinline TelemetryString() { new (reinterpret_cast<NoThrowPlace*>(storage)) ECBase::ECString(); }
    __forceinline TelemetryString(const wchar_t* s) { new (reinterpret_cast<NoThrowPlace*>(storage)) ECBase::ECString(s); }
    __forceinline TelemetryString(int (*f)()) { new (reinterpret_cast<NoThrowPlace*>(storage)) ECBase::ECString((long)((Stub*)f())->GetDword_0x0(), 0); }
    __forceinline TelemetryString(long n, const wchar_t* fmt) { new (reinterpret_cast<NoThrowPlace*>(storage)) ECBase::ECString(n, fmt); }
    __forceinline TelemetryString(unsigned long n, const wchar_t* fmt) { new (reinterpret_cast<NoThrowPlace*>(storage)) ECBase::ECString(n, fmt); }
    __forceinline TelemetryString(double n, const wchar_t* fmt) { new (reinterpret_cast<NoThrowPlace*>(storage)) ECBase::ECString(n, fmt); }
    __forceinline ~TelemetryString() { get()->~ECString(); }
};
#pragma warning(pop)

struct AchievementLess {
    bool operator()(OnlineFeatures::Achievement* a, OnlineFeatures::Achievement* b) const;
};

}  // namespace

// FUNCTION: 0x0047D3B0
void OnlineFeatures::RequestTermsOfService()
{
    if (FUN_0041E250() != 0) {
        if (((FeslTosService*)FUN_0041E250())->vf04() != 0) {
            if (((FeslTosService*)FUN_0041E250())->vf04()->vf00() != 0) {
                ((FeslTosService*)FUN_0041E250())->vf04()->vf1c(p6D14, str6C20.ToNarrow().c_str());
                ((FeslTosService*)FUN_0041E250())->vf04()->vf00()->FUN_00433700(p6D14, this, &OnlineFeatures::OnTermsOfServiceDownloaded, 0, 10000);
            }
        }
    }
}

// FUNCTION: 0x0047DC60
void OnlineFeatures::MergeOnlineAchievements()
{
    {
        FeslAchList* list;
        (FeslAchList* volatile&)list = 0;
        if (FUN_0041E250()) {
            FeslAchManager* manager = (FeslAchManager*)((FeslServiceRoot*)FUN_0041E250())->vf3C();
            if (manager) {
                FeslAchCategory* category = manager->v28("default");
                if (category)
                    (FeslAchList* volatile&)list = category->vC();
            }
        }

        for (unsigned i = 0; i < vec6EF0.InlineSize(); ++i) {
            if (vec6EF0[i].unk10C)
                vec6EF0[i].unk10E = 1;
            if (list) {
                FeslAchItem* award = list->v8(vec6EF0[i].str00.ToNarrow().c_str());
                if (award) {
                    if (award->v1C()) {
                        vec6EF0[i].unk10C = 1;
                        vec6EF0[i].unk10E = 1;
                    }
                    Fesl::FeslDateTime* date = award->v20();
                    if (date && date->year > 1970)
                        DateTimeLocalization::FormatDate(date->ToTime64(), &static_cast<Achievement*>(vec6EF0.At(i))->strD4);
                }
            }
        }
    }

    {
        FeslAchList* list;
        (FeslAchList* volatile&)list = 0;
        if (FUN_0041E250()) {
            FeslAchManager* manager = (FeslAchManager*)((FeslServiceRoot*)FUN_0041E250())->vf3C();
            if (manager) {
                FeslAchCategory* category = manager->v28("specialization");
                if (category)
                    (FeslAchList* volatile&)list = category->vC();
            }
        }

        for (unsigned i = 0; i < vec6EF0.InlineSize(); ++i) {
            if (vec6EF0[i].unk10C)
                vec6EF0[i].unk10E = 1;
            if (list) {
                FeslAchItem* award = list->v8(vec6EF0[i].str00.ToNarrow().c_str());
                if (award) {
                    if (award->v1C()) {
                        vec6EF0[i].unk10C = 1;
                        vec6EF0[i].unk10E = 1;
                    }
                    Fesl::FeslDateTime* date = award->v20();
                    if (date && date->year > 1970)
                        DateTimeLocalization::FormatDate(date->ToTime64(), &vec6EF0[i].strD4);
                }
            }
        }
    }
}

// FUNCTION: 0x0047E150
void OnlineFeatures::SyncAchievementsFromAwards()
{
    if (FUN_0041E250()) {
        FeslAchManager* store = (FeslAchManager*)((FeslServiceRoot*)FUN_0041E250())->vf3C();
        if (store) {
            for (unsigned i = 0; i < vec6EF0.InlineSize(); ++i) {
                FeslAchCategory* x = store->v28(AchievementAtInline(vec6EF0, i)->str1C.ToNarrow().c_str());
                if (x) {
                    FeslAchList* y = x->vC();
                    if (y) {
                        FeslAchItem* z = y->v8(static_cast<Achievement*>(vec6EF0.At(i))->str00.ToNarrow().c_str());
                        if (z) {
                            unsigned char v = z->v1C();
                            static_cast<Achievement*>(vec6EF0.At(i))->unk10C = v;
                            Fesl::FeslDateTime* r = z->v20();
                            if (r && r->year > 0x7b2)
                                DateTimeLocalization::FormatDate(r->ToTime64(), &static_cast<Achievement*>(vec6EF0.At(i))->strD4);
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x0047E370
void OnlineFeatures::OnPersonaListFailed(int errorCode)
{
    ECBase::ECString errorText = GetFeslErrorText(errorCode, 0, 0);
    if (errorCode == 0x15) {
        ECBase::ECString dragon(L"DragonAge_");
        dragon.append(ECBase::ECString((long)rand(), 0));
        if (dragon.size() > 0x3f) dragon = dragon.Left(0x3f);
        FeslPersonaBuffer text(dragon.ToNarrow().c_str());
        ((FeslPersonaManager*)FUN_0041E260())->vf54(&text);
    } else if (g_clientExoApp != 0) {
        IGUISystem* system = g_clientExoApp->guiSystem;
        if (system) {
            GUI::GUILogin* login = static_cast<GUI::GUILogin*>(system->Scene(0x27));
            if (login) login->ShowErrorResult(errorCode, 0, 0);
        }
    }
}

// FUNCTION: 0x0047E560
void OnlineFeatures::OnCountryListReceived(void* countryList)
{
    GUI::GUILogin* gui = 0;
    IGUISystem* gs = 0;
    FeslCountryList* countries = (FeslCountryList*)countryList;
    if (g_clientExoApp != 0) {
        gs = g_clientExoApp->guiSystem;
    }
    if (gs != 0) {
        gui = static_cast<GUI::GUILogin*>(gs->Scene(0x27));
    }
    if (gui != 0) {
        gui->ClearCountryList();
        gui->ClearLanguageList();
        int count = countries->GetCount();
        ECBase::ECString selected(*LocString(0x5c05b).GetText());
        int i = 0;
        if (count > 0) {
            do {
                const char* code;
                void* entry = countries->GetEntry(i);
                code = (const char*)((char*)entry + 0x80);
                bool isSel = false;
                if (ECBase::ECString(code) == selected) isSel = true;
                gui->AddCountryEntry(code, (const char*)entry, isSel);
                i = i + 1;
            } while (i < count);
        }
        gui->FillLanguageList();
        gui->flag308 = true;
    }
    FeslPersonaManager* target = (FeslPersonaManager*)FUN_0041E260();
    target->vf40(str6C20.ToNarrow().c_str());
    unkE6 = 1;
    attr94.Set(true);
}

#pragma auto_inline(off)
// FUNCTION: 0x0047E780
void OnlineFeatures::OnPersonaListReceived(void* personaList)
{
    FeslPersonaList* plist = (FeslPersonaList*)personaList;
    unkDD = 1;
    attr64.Set(true);
    attr74.Set(false);
    if (plist->vf00() > 0) {
        ((FeslPersonaManager*)FUN_0041E260())->vf58(plist->vf04(0));
    } else {
        ECBase::ECString name(L"DragonAge_");
        name.append(ECBase::ECString((long)rand(), 0));
        if (name.size() > 0x3f) name = name.Left(0x3f);
        FeslPersonaBuffer buffer(name.ToNarrow().c_str());
        ((FeslPersonaManager*)FUN_0041E260())->vf54(&buffer);
    }
}
#pragma auto_inline(on)

// FUNCTION: 0x0047E960
void OnlineFeatures::LogAwardList(void* awardList)
{
    if (!awardList) return;
    FeslAwardList* list = (FeslAwardList*)awardList;
    int i = 0;
    if (list->GetCount() > 0) {
        do {
            {
                FeslAwardEntry* e = list->GetAt(i);
                ECBase::ECString name(e->GetName());
                ECBase::ECString line;
                if (e->IsOffline()) {
                    const wchar_t* p = name.c_str();
                    ECBase::ECString::Format(&line, L"Offline %s = %d (count %d)", p, e->GetCountOf(), e->GetValue());
                    line.ToNarrow();
                } else {
                    const wchar_t* p = name.c_str();
                    ECBase::ECString::Format(&line, L"Online %s = %d (count %d)", p, e->GetCountOf(), e->GetValue());
                    line.ToNarrow();
                }
            }
            ++i;
        } while (i < list->GetCount());
    }
}

// FUNCTION: 0x0047EC00
void OnlineFeatures::LoadAchievementDefinitions(void* sink)
{
    if (sink) {
        C2DASource* table = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(0x10c));
        if (table) {
            typedef int (__thiscall *RowCount)(C2DASource*);
            int count = reinterpret_cast<RowCount>((*reinterpret_cast<void***>(table))[5])(table);
            if (count > 400) count = 400;
            int i = 0;
            unsigned rowId = -1;
            int okCount = 0;
            ECBase::ECString name;
            ECBase::ECString description;
            if (count > 0) {
                FeslDefEntry* row = reinterpret_cast<FeslDefEntry*>(definitions.entries);
                do {
                    if (table->GetIntByIndices(i, 0, (int*)&rowId) &&
                        table->GetStringByRowId(rowId, 0xbb263395, &name) &&
                        table->GetStringByRowId(rowId, 0x781b98a7, &description) &&
                        rowId <= 399 && name.size() < 32) {
                        row->FUN_00437540(name.ToNarrow().c_str());
                        ((FeslTextOwner*)row)->SetText(description.ToNarrow().c_str());
                        ++okCount;
                        ++row;
                    }
                    ++i;
                } while (i < count);
            }
            ((FeslAchievementSink*)sink)->vf00(definitions.entries, okCount);
        }
    }
}

// FUNCTION: 0x0047F3B0
void OnlineFeatures::LoadProfileOfferList()
{
    if (file6F10 == 0) {
        return;
    }
    Gff4::BlockRef root = file6F10->GetRootRef();
    if (offerMgr == 0) {
        return;
    }
    ECBase::ECDynArray<AddInItem>* arr = offerMgr->GetAddInItems();
    Gff4::BlockRef list;
    root.GetStructListField(&list, 0x65f5);
    if (arr == 0 || list.block == 0) {
        return;
    }
    int count = (int)arr->GetCount();
    int listCount = (int)list.GetListCount();
    for (int k = 0; k < listCount; ++k) {
        for (int j = 0; j < count; ++j) {
            Gff4::BlockRef elem;
            list.GetStructListElement(&elem, k);
            ECBase::ECString name = elem.GetStringById(0x65f6, ECBase::ECString());
            if (name == (*arr)[j].w38) {
                (*arr)[j].unk1a4 = elem.GetUInt8(0x65f7, reinterpret_cast<unsigned char*>(&ECBase::ECString())) != 0;
            }
        }
    }
}

// FUNCTION: 0x0047FC70
void OnlineFeatures::RegisterMessageHandlers()
{
    OnlineFeatures* self = (OnlineFeatures*)MessageRegistry::Get();
    self->RegisterHandler_ReConnectMessage();
}

#pragma inline_depth(0)
// FUNCTION: 0x0047FF00
void OnlineFeatures::SendHardwareTelemetry()
{
    TelemetryString version(EngineServices::GetBuildVersion);
    {
        PROCESS_MEMORY_COUNTERS counters;
        SendOnlineTelemetry(0x47414d45, 0x47564552, version.get(), 0);
        struct { DWORD type; DWORD reserved; } value;
        DWORD size = 256;
        value.type = 1;
        {
            HKEY key;
            wchar_t data[256];
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0, 1, &key) == 0) {
                LONG result = RegQueryValueExW(key, L"~MHz", 0, &value.type, (BYTE*)data, &size);
                RegCloseKey(key);
                if (result == 0 && size - 1 <= 255) {
                    unsigned mhz = *(DWORD*)data;
                    TelemetryString text;
                    ECBase::ECString::Format(text.get(), L"%u", mhz);
                    SendOnlineTelemetry(0x48445752, 0x48435055, text.get(), 0);
                }
            }
            size = 256;
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\DirectX", 0, 1, &key) == 0) {
                value.type = 1;
                LONG result = RegQueryValueExW(key, L"Version", 0, &value.type, (BYTE*)data, &size);
                RegCloseKey(key);
                if (result == 0 && size - 1 <= 255) {
                    TelemetryString text((wchar_t*)data);
                    SendOnlineTelemetry(0x48445752, 0x48445856, text.get(), 0);
                }
            }
        }
        unsigned gpu = D3DDriver::D3DGraphicsDriverManager::Get()->vf24();
        if (gpu > 0) {
            TelemetryString text((unsigned long)gpu, 0);
            SendOnlineTelemetry(0x48445752, 0x48475055, text.get(), 0);
        }
        CClientOptions* options = g_ClientOptions;
        if (options) {
            int width = options->resolutionWidth.Get();
            int height = options->resolutionHeight.Get();
            TelemetryString text;
            ECBase::ECString::Format(text.get(), L"%ix%i", width, height);
            SendOnlineTelemetry(0x48445752, 0x48524553, text.get(), 0);
        }
        GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters));
        TelemetryString memory((double)counters.WorkingSetSize + (double)counters.PagefileUsage, 0);
        *memory.get() = memory.get()->Left(memory.get()->find(L'.', 0));
        SendOnlineTelemetry(0x48445752, 0x48435052, memory.get(), 0);
        TelemetryString sound;
        if (SoundManager::Get()->GetSpeakerModeName(sound.get()))
            SendOnlineTelemetry(0x47414d45, 0x48415544, sound.get(), 0);
    }
}
#pragma inline_depth(8)

// FUNCTION: 0x00480300
void OnlineFeatures::OnAwardsRetrieved(int errorCode)
{
    int zero = 0;
    if (errorCode != 0) {
        ECBase::ECString msg = GetFeslErrorText(errorCode, zero, (void*)zero);
        msg.ToNarrow();
        unk13C = 0;
    } else {
        if (FUN_0041E250() != 0) {
            FeslAchManager* b = (FeslAchManager*)((FeslServiceRoot*)FUN_0041E250())->vf3C();
            if (b != (FeslAchManager*)zero) {
                FeslAwardCategoryList* c = (FeslAwardCategoryList*)b->v24();
                if (c != (FeslAwardCategoryList*)zero) {
                    int i = 0;
                    if (c->vf04() > 0) {
                        do {
                            FeslAwardCategoryHolder* d = (FeslAwardCategoryHolder*)c->vf0C(i);
                            if (d != 0) {
                                void* award = d->vf0C();
                                if (award != 0) {
                                    unk13C = 1;
                                    LogAwardList(award);
                                }
                            }
                            i = i + 1;
                        } while (i < c->vf04());
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00480440
unsigned char OnlineFeatures::LoadProfile(Gff4::BlockRef* root, ECBase::ECString* name, unsigned char useDefault)
{
    if (offerMgr) offerMgr->ClearSecondOffers();
    Gff4::BlockRef list;
    if (root->block && (root->GetStructListField(&list, 0x6593), list.block)) {
        unsigned char found = 0;
        ECBase::ECString first;
        for (unsigned i = 0; i < list.GetListCount(); ++i) {
            Gff4::BlockRef entry;
            list.GetStructListElement(&entry, i);
            if (entry.block) {
                ECBase::ECString profile = entry.GetStringById(0x6594, ECBase::ECString());
                if (!i) first = profile;
                if (profile == *name) {
                    if (entry.HasField(0x6595) && FUN_0041E250() && ((FeslServiceRoot*)FUN_0041E250())->vf3C()) {
                        Gff4::BlockRef data;
                        entry.GetStructFieldRef(&data, 0x6595);
                        if (data.block) {
                            unsigned n = data.GetListCount();
                            if (n > 0) {
                                char* buf = (char*)::operator new(n);
                                for (unsigned j = 0; j < n; ++j) buf[j] = data.GetListElementByte(j);
                                ((FeslAchManager*)((FeslServiceRoot*)FUN_0041E250())->vf3C())->v14(buf, n);
                                for (unsigned j = 0; j < n; ++j) buf[j] = data.GetListElementByte(j);
                                ImportLocalAchievementData(buf, n);
                                if (buf) ::operator delete(buf);
                            }
                        }
                    }
                    Gff4::BlockRef items;
                    entry.GetStructListField(&items, 0x6596);
                    if (items.block) {
                        for (unsigned j = 0; j < items.GetListCount(); ++j) {
                            Gff4::BlockRef item;
                            items.GetStructListElement(&item, j);
                            if (item.block) {
                                unsigned id = item.GetRawDword(0x6597, reinterpret_cast<unsigned int*>(&ECBase::ECString()));
                                if (id < 400 && id < vec6EF0.InlineSize()) {
                                    if (item.GetRawDword(0x6598, reinterpret_cast<unsigned int*>(&ECBase::ECString())))
                                        static_cast<Achievement*>(vec6EF0.At(id))->unk10F = 1;
                                    if (item.GetRawDword(0x6599, reinterpret_cast<unsigned int*>(&ECBase::ECString())))
                                        static_cast<Achievement*>(vec6EF0.At(id))->unk10E = 1;
                                    static_cast<Achievement*>(vec6EF0.At(id))->unk114 = item.GetRawDword(0x659a, reinterpret_cast<unsigned int*>(&ECBase::ECString()));
                                    static_cast<Achievement*>(vec6EF0.At(id))->strD4 = item.GetStringById(0x659b, ECBase::ECString());
                                }
                            }
                        }
                    }
                    strB = *name;
                    found = 1;
                }
                ApplyAddInChanges((int)&entry);
            }
        }
        if (found == 1) return 1;
        if (useDefault && first.size()) return LoadProfile(root, &first, 0);
    }
    return 0;
}

// FUNCTION: 0x00480980
bool OnlineFeatures::ForScript_GetOnlineStatistic(ECBase::ECString name, int flags)
{
    if (unkDE) {
        char buf[128];
        buf[0] = 0;
        memset(buf + 1, 0, 127);
        struct { char* p; unsigned lo, hi; int one; int unused; } args;
        args.p = buf;
        args.lo = 0;
        args.hi = 0;
        args.one = 0;
        *(unsigned __int64*)&args.lo = ((FeslServiceRoot*)FUN_0041E250())->vf48()->vf28()->vf08();
        args.one = 1;
        CopyNarrowText(buf, name.ToNarrow().c_str());
        ((FeslServiceRoot*)FUN_0041E250())->vf1C()->vf10(p6D0C, &args.lo, &args.p, 1, flags, 0);
        if (((Stub*)p6D0C)->IsDwordSet_0x20() != 1 && ((Stub*)p6D0C)->GetDword_0x20() == 0) {
            ((FeslServiceRoot*)FUN_0041E250())->vf1C()->vf00()->FUN_00433700(p6D0C, this, &OnlineFeatures::OnStatisticReceived, 0, 10000);
            return true;
        }
        GetFeslErrorText((int)((Stub*)p6D0C)->GetDword_0x20(), 0, 0);
    }
    return false;
}

// FUNCTION: 0x00480FB0
void OnlineFeatures::OnLoginFailed(int code, int arg1, int arg2)
{
    if (g_clientExoApp != 0) {
        IGUISystem* sys = g_clientExoApp->guiSystem;
        if (sys != 0) {
            GUI::GUILogin* login = static_cast<GUI::GUILogin*>(sys->Scene(0x27));
            if (login != 0) {
                login->ShowErrorResult(code, arg1, (const wchar_t*)arg2);
            }
        }
    }
    if (str6C58.size() != 0) {
        RemoveCurrentAccountProfile();
        Gff4::BlockRef ref = file6F10->GetRootRef();
        if (ref.block != 0) {
            LoadProfile(&ref, &strB, 1);
        }
    }
}

// FUNCTION: 0x00481030
unsigned char OnlineFeatures::LoadProfileFile(ECFileAccess::FileAccess* file, int a2)
{
    if (file->handle != INVALID_HANDLE_VALUE) {
        Gff4::RootedFile* old = file6F10;
        if (old != 0) {
            old->~RootedFile();
            ::operator delete(old);
            file6F10 = 0;
        }
        unsigned int size = file->Size();
        if (!file->Size()) return 0;
        void* buf = ::operator new(size);
        if (file->Read(buf, 1, size) == size) {
            Gff4::RootedFile* rf = new Gff4::RootedFile();
            file6F10 = rf;
            if (!rf) return 0;
            if (!rf->Load(buf, size)) {
                Gff4::RootedFile* old = file6F10;
                if (old) { old->~RootedFile(); ::operator delete(old); file6F10 = 0; }
                return 0;
            }
            if (!file6F10->IsRootBlockValid()) {
                Gff4::RootedFile* old = file6F10;
                if (old) { old->~RootedFile(); ::operator delete(old); file6F10 = 0; }
                return 0;
            }
            Gff4::BlockRef ref = file6F10->GetRootRef();
            if (ref.block) {
                if (EngineServices::GetBuildVersion())
                    ((Stub*)EngineServices::GetBuildVersion())->GetDword_0x0();
                unsigned int value = 0;
                ref.GetRawDword(26000, &value);
                ECBase::ECString name = ref.GetStringById(0x6592, ECBase::ECString());
                LoadProfile(&ref, &name, 1);
            }
        }
        if (buf) ::operator delete(buf);
        unk6B90 = 1;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00486350
void OnlineFeatures::Shutdown()
{
    if (unk62 == 0) {
        dadm.Shutdown();
        ECBase::ECDynArray<int>* la = &vec11C;
        while (la->InlineSize() != 0) {
            la->RemoveAt(0);
        }
        la = &vec6B80;
        while (la->InlineSize() != 0) {
            la->RemoveAt(0);
        }
        if (Fesl::Allocator::GetInstance() != 0) {
            if (httpManager != 0) {
                httpManager->queue.Clear(false);
                httpManager->Abort();
                httpManager->Shutdown();
            }
            if (unkE1 != 0) {
                FeslCleanupBlob* b = (FeslCleanupBlob*)p6CE0;
                if (b != 0) {
                    b->FUN_004244C0();
                    ::operator delete(b);
                    p6CE0 = 0;
                }
                b = (FeslCleanupBlob*)p6CE4;
                if (b != 0) {
                    b->FUN_004244C0();
                    ::operator delete(b);
                    p6CE4 = 0;
                }
                unkE1 = 0;
            }
            if (unkE0 != 0 && FUN_0041E250() != 0) {
                if (((FeslServiceRoot*)FUN_0041E250())->vf3C() != 0) {
                    ((FeslAchManager*)((FeslServiceRoot*)FUN_0041E250())->vf3C())->v8((char*)this + 4);
                    unkE0 = 0;
                }
            }
            if (unk6D08 != 0) {
                FeslCleanupBlob* b = (FeslCleanupBlob*)p6D0C;
                if (b != 0) {
                    b->FUN_004244C0();
                    ::operator delete(b);
                    p6D0C = 0;
                }
                b = (FeslCleanupBlob*)p6D10;
                if (b != 0) {
                    b->FUN_004244C0();
                    ::operator delete(b);
                    p6D10 = 0;
                }
                unk6D08 = 0;
            }
            FeslCleanupBlob* b14 = (FeslCleanupBlob*)p6D14;
            if (b14 != 0) {
                b14->FUN_004244C0();
                ::operator delete(b14);
                p6D14 = 0;
            }
            if (lockerManager != 0) {
                if (lockerManager->unk20 != 0) {
                    DirtySDK::LockerApiAbort(lockerManager->unk20);
                }
                lockerManager->Disconnect();
            }
            if (offerMgr != 0) {
                offerMgr->ReleaseAllOfferSources();
            }
            FeslShutdownEngine* eng = (FeslShutdownEngine*)FUN_0041E260();
            if (eng != 0) {
                eng->Log(5, "Shutdown");
                while (unkDC != 0) {
                    FUN_0042EBD0();
                    Sleep(100);
                }
                eng->Release(this);
            }
            LockerManager* lm = lockerManager;
            if (lm != 0) {
                lm->~LockerManager();
                ::operator delete(lm);
                lockerManager = 0;
            }
            OfferManager* om = offerMgr;
            if (om != 0) {
                om->~OfferManager();
                ::operator delete(om);
                offerMgr = 0;
            }
            if (contentManager != 0) {
                delete contentManager;
                contentManager = 0;
            }
            if (contentManager2 != 0) {
                delete contentManager2;
                contentManager2 = 0;
            }
            HttpManager* hm = httpManager;
            if (hm != 0) {
                hm->~HttpManager();
                ::operator delete(hm);
                httpManager = 0;
            }
            FUN_00427E20();
            Fesl::Allocator::Shutdown();
            if (p6EE8 != 0) {
                ::operator delete(p6EE8);
                p6EE8 = 0;
            }
        }
        Gff4::RootedFile* rf = file6F10;
        if (rf != 0) {
            rf->~RootedFile();
            ::operator delete(rf);
            file6F10 = 0;
        }
        unk62 = 1;
    }
}

// FUNCTION: 0x00486640
void OnlineFeatures::QueueGameRecord(void* first, void* second, int* value)
{
    OnlineRec84 rec;
    rec.first.Set(first);
    rec.second.Set(second);
    rec.value = *value;
    vec6CE8.push_back(rec);
}

// FUNCTION: 0x004866D0
void OnlineFeatures::OnConnectionLost(int code)
{
    bool reconnecting = false;
    if (unkDD == 1) {
        reconnecting = true;
    }
    unkDC = 0;
    unkE6 = 0;
    attr94.Set(false);
    unkDD = 0;
    unkDE = 0;
    attr64.Set(false);
    attr74.Set(false);
    attr84.Set(false);
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0 && contentManager != 0) {
        contentManager->SetWalletBalance(-2);
    }
    if (httpManager != 0) {
        httpManager->queue.Clear(false);
        httpManager->Abort();
    }
    if (lockerManager != 0) {
        if (lockerManager->unk20 != 0) {
            DirtySDK::LockerApiAbort(lockerManager->unk20);
        }
        lockerManager->Disconnect();
    }
    unkE8 = 1;
    unkE4 = 1;
    BeginConnect();
    if (reconnecting) {
        if (g_clientExoApp != 0) {
            IGUISystem* gs = g_clientExoApp->guiSystem;
            if (gs != 0) {
                GUI::GUILogin* login = static_cast<GUI::GUILogin*>(gs->Scene(0x27));
                if (login != 0) {
                    login->ShowErrorResult(code, 0, 0);
                }
            }
        }
    }
    if (!Stub::ReturnFalse() && EngineServices::Get() != 0) {
        ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x96c, 0x2e, L"Online connection lost.");
    }
}

// FUNCTION: 0x00486830
void OnlineFeatures::OnConnectionClosed()
{
    unkDC = 0;
    unkE6 = 0;
    attr94.Set(false);
    unkE8 = 0;
    unkDD = 0;
    attr64.Set(false);
    attr74.Set(false);
    attr84.Set(false);
    unkDE = 0;
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0 && contentManager != 0) {
        contentManager->SetWalletBalance(-2);
    }
    if (httpManager != 0) {
        httpManager->queue.Clear(false);
        httpManager->Abort();
    }
    if (lockerManager != 0) {
        int v = lockerManager->unk20;
        if (v != 0) {
            DirtySDK::LockerApiAbort(v);
        }
        lockerManager->Disconnect();
    }
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get() != 0) {
            ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x99e, 0x2e, L"Online connection closed.");
        }
    }
}

// FUNCTION: 0x00486930
void OnlineFeatures::OnTermsOfServiceReceived(void* text)
{
    if (g_clientExoApp != 0) {
        GUI::DragonAgeGUISystem* gui = static_cast<GUI::DragonAgeGUISystem*>(g_clientExoApp->guiSystem);
        if (gui != 0) {
            gui->HideAndUnstack(0x27);
            GUI::GUILogin* login = static_cast<GUI::GUILogin*>(g_clientExoApp->guiSystem->Scene(0x27));
            if (login != 0) {
                login->SetTOSText(text);
                if (login->flag308) {
                    vec11C.push_back(0x33);
                    return;
                }
                gui->CloseScene(0x31);
                vec11C.push_back(0x35);
            }
        }
    }
}

// FUNCTION: 0x004869D0
void OnlineFeatures::OnAuthFailed(int a, int b, int c)
{
    attr74.Set(false);
    if (g_clientExoApp != 0) {
        IGUISystem* gs = g_clientExoApp->guiSystem;
        if (gs != 0) {
            GUI::GUILogin* login = static_cast<GUI::GUILogin*>(gs->Scene(0x27));
            if (login != 0) {
                login->ShowErrorResult(a, b, (const wchar_t*)c);
            }
        }
    }
    if (unkE3 != 0) {
        unkE3 = 0;
        int sceneId = 0x27;
        vec11C.push_back(sceneId);
    }
    if (str6C58.size() != 0) {
        RemoveCurrentAccountProfile();
        Gff4::BlockRef ref = file6F10->GetRootRef();
        if (ref.block != 0) {
            LoadProfile(&ref, &strB, 1);
        }
    }
}

// FUNCTION: 0x00486B80
void OnlineFeatures::InitializeOfflineAchievements()
{
    C2DASource* table = (C2DASource*)g_rules->gdaStore->FindTable(0x10c);
    if (table) {
        int count = ((int (__thiscall*)(C2DASource*))(*(void***)table)[5])(table);
        if (count > 400) {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L"InitializeOfflineAchievements(): Error. Too many achievements! (%d > %d). Skipping additional achievements.", count, 400);
            (msg.*reinterpret_cast<InlineNarrowReturn (ECBase::ECString::*)() const>(&ECBase::ECString::ToNarrow))();
            if (!Stub::ReturnFalse() && EngineServices::Get())
                ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x13de, 0, msg.c_str());
            count = 400;
        }
        int id = -1, maxid = 0;
        int scanRow = 0;
        if (count > 0) {
            do {
                if (table->GetIntByIndices(scanRow, 0, &id) && id > maxid) maxid = id;
                ++scanRow;
            } while (scanRow < count);
            if (maxid >= 400) {
                ECBase::ECString msg;
                ECBase::ECString::Format(&msg, L"InitializeOfflineAchievements(): Error. Achievement ID is too large! (%d > %d). Skipping additional achievements.", id, 400);
                (msg.*reinterpret_cast<InlineNarrowReturn (ECBase::ECString::*)() const>(&ECBase::ECString::ToNarrow))();
                if (!Stub::ReturnFalse() && EngineServices::Get())
                    ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x13f4, 0x2e, msg.c_str());
            }
        }
        ECBase::ECDynArray<Achievement*>& list = *reinterpret_cast<ECBase::ECDynArray<Achievement*>*>(&vec6F00);
        list.Clear(false);
        ECBase::ECDynArray<Achievement>& items = vec6EF0;
        unsigned achievementCount = items.InlineSize();
        if (achievementCount < (unsigned)(maxid + 1)) items.resize(maxid + 1);
        ECBase::ECString name, group, extra;
        int a = -1, b = -1, c = -1, d = -1, e = -1, f = 0, g = 0, h = 1, j = 0, k = -1;
        for (int i = 0; i < count; i++) {
            if (!table->GetIntByIndices(i, 0, &id) || !table->GetStringByRowId(id, 0xbb263395, &name) || !table->GetStringByRowId(id, 0x781b98a7, &group)) continue;
            table->GetIntByRowId(id, 0xa77dbfd8, &a);
            table->GetIntByRowId(id, 0x50a903b6, &b);
            table->GetIntByRowId(id, 0x364dee94, &c);
            table->GetIntByRowId(id, 0xc2ce7b64, &d);
            table->GetIntByRowId(id, 0x04dda99a, &e);
            table->GetIntByRowId(id, 0x6266d022, &f);
            table->GetStringByRowId(id, 0xbcddb871, &extra);
            table->GetIntByRowId(id, 0x40eaea0e, &g);
            table->GetIntByRowId(id, 0xe43d219b, &h);
            table->GetIntByRowId(id, 0x1b551776, &j);
            table->GetIntByRowId(id, 0x931e39a0, &k);
            items[id].unk3C = id;
            items[id].str00 = name;
            items[id].str1C = group;
            if (h >= 0) {
                if (id < 0 || id >= 400) {
                    ECBase::ECString msg;
                    ECBase::ECString::Format(&msg, L"InitializeOfflineAchievements(): There was an Achievement.2da error. The 2da contains an Invalid ID (%d)! Skipping achievement", id);
                    (msg.*reinterpret_cast<InlineNarrowReturn (ECBase::ECString::*)() const>(&ECBase::ECString::ToNarrow))();
                } else if (name.size() >= 32) {
                    ECBase::ECString msg;
                    ECBase::ECString::Format(&msg, L"InitializeOfflineAchievements(): There was an Achievement.2da error. AchievementID=%d (%s) in the Achievement.2da is too long (>= 32 characters)! Skipping achievement", id, name.c_str());
                    (msg.*reinterpret_cast<InlineNarrowReturn (ECBase::ECString::*)() const>(&ECBase::ECString::ToNarrow))();
                } else {
                    static_cast<Achievement*>(items.At(id))->unk40 = i;
                    static_cast<Achievement*>(items.At(id))->unk120 = k;
                    if (group == "default") static_cast<Achievement*>(items.At(id))->unk38 = 1;
                    static_cast<Achievement*>(items.At(id))->str48 = *LocString(a).GetText();
                    static_cast<Achievement*>(items.At(id))->str64 = *LocString(b).GetText();
                    static_cast<Achievement*>(items.At(id))->str80 = *LocString(c).GetText();
                    static_cast<Achievement*>(items.At(id))->str9C = *LocString(d).GetText();
                    if (e > 0) static_cast<Achievement*>(items.At(id))->strB8 = *LocString(e).GetText();
                    static_cast<Achievement*>(items.At(id))->strF0 = extra;
                    static_cast<Achievement*>(items.At(id))->unk44 = f;
                    if (g) static_cast<Achievement*>(items.At(id))->unk10D = 1; else static_cast<Achievement*>(items.At(id))->unk10D = 0;
                    if (j) static_cast<Achievement*>(items.At(id))->unk118 = 1; else static_cast<Achievement*>(items.At(id))->unk118 = 0;
                    if (!unk6EEC || static_cast<Achievement*>(items.At(id))->unk110 == -1) {
                        static_cast<Achievement*>(items.At(id))->unk10C = 0;
                        static_cast<Achievement*>(items.At(id))->unk110 = h;
                        static_cast<Achievement*>(items.At(id))->unk114 = 0;
                    }
                    Achievement* p = static_cast<Achievement*>(items.At(id));
                    list.push_back(p);
                }
            } else {
                items[id].unk110 = -1;
            }
        }
    }
    ECBase::ECDynArray<Achievement*>& list = *reinterpret_cast<ECBase::ECDynArray<Achievement*>*>(&vec6F00);
    std::sort(list.begin(), list.end(), AchievementLess());
    unk6EEC = 1;
}

// FUNCTION: 0x00487730
void __cdecl OnlineFeatures::OnGameRecordCallback(void* response, void* owner)
{
    OnlineFeatures* self = (OnlineFeatures*)owner;
    if (response != 0) {
        if (!((FeslGameRecordResponse*)response)->FUN_0041FCE0()) {
            GameRecordBlob obj;
            obj.FUN_004230A0(response);
            GameRecordHalf first = obj.hi;
            GameRecordHalf second = obj.lo;
            int value = obj.tail;
            self->QueueGameRecord(&first, &second, &value);
        }
    }
}

namespace Gff4 {
struct FileArgument { Gff4::RootedFile* file; };
int __fastcall DefineSaveprofileProfileStruct(OnlineFeatures* context, FileArgument file);
int __fastcall DefineSaveprofileAddinStruct(OnlineFeatures* context, FileArgument file);
int __fastcall DefineSaveprofileOfferStruct(OnlineFeatures* context, FileArgument file);

static __forceinline void AddProfileTemplateField(Template& t, unsigned int id, unsigned int type) {
    typedef void (Template::*DeclaredMethod)(unsigned int, FieldType);
    typedef void (Template::*TypeWordMethod)(unsigned int, TypeWord);
    DeclaredMethod method = &Template::AddField;
    (t.*reinterpret_cast<TypeWordMethod>(method))(id, TypeWord(type));
}
}  // namespace Gff4

extern wchar_t DAT_00AEB520[];
extern wchar_t DAT_00AEB524[];

namespace {

struct FUN_004313C0_Fields {
    char a[0x148];
    Fesl::FeslDate date;
    char b[0x1f0];
    FUN_004313C0_Fields(const char*, const char*, const Fesl::FeslDate*, const char*, const char*, const char*, char, char);
    ~FUN_004313C0_Fields();
    void FUN_004316E0(const char* s);
};

typedef void (__thiscall *CreateAccountCallback)(void*, FUN_004313C0_Fields*, bool);

class FeslLogoutTarget {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C(const char*);
    virtual void vf50(const char*, const char*, bool); virtual void vf54();
    virtual void vf58(); virtual void vf5C(); virtual void vf60(int level, const char* msg);
};

class FeslAchListEntry {
public:
    virtual void vf00();
    virtual const char* GetName();
    virtual const char* GetValue();
};

class FeslAchListRecv {
public:
    virtual void vf00();
    virtual int GetCount();
    virtual void vf08();
    virtual FeslAchListEntry* GetEntry(int index);
};

}  // namespace

// FUNCTION: 0x004877D0
ECBase::ECString OnlineFeatures::GetResultText(int key)
{
    ECBase::ECString& s = textTable.entries[(unsigned int)key];
    if (s != (const wchar_t*)0)
        return textTable.entries[(unsigned int)key];
    return textTable.entries[0];
}

// FUNCTION: 0x004885D0
void OnlineFeatures::UnlockPendingErfSources()
{
    if (vec6C90.size() != 0) {
        g_addInsManager.ClearAddInSeenFlags();
        for (unsigned int index = 0; index < vec6C90.size(); index = index + 1) {
            ECResMan::ErfSource* src = static_cast<const ECBase::ECDynArray<ECResMan::ErfSource*>&>(vec6C90)[index];
            if (UnlockErfSource(src)) {
                vec6C90.RemoveAt(index);
                index = index - 1;
                src->LoadDirectory();
            }
        }
    }
}

// FUNCTION: 0x00488CF0
void OnlineFeatures::ProcessHttpResponses()
{
    HttpManager* manager = httpManager;
    if (manager != 0) {
        ECBase::ECDynArray<OnlineRec24>* responses = &manager->records;
        if (responses == 0) return;
        int n = responses->InlineSize();
        int idx = n - 1;
        if (idx >= 0) {
            do {
                OnlineRec24* response = responses->GetOrDefault(idx);
                if (response->id == 0x1a) {
                    if (response->status == 200) {
                        ECBase::ECString* sb = &response->payload;
                        long result = sb->WideToLongSigned();
                        if (result == 0) {
                            unsigned char connected = unkDC;
                            unkEC = connected ? 0 : (result == 0);
                            SmartData::Attribute<bool>* opt = &g_ClientOptions->shownServerClosed;
                            bool shownBefore = opt->Get();
                            if (!shownBefore) {
                                opt->Set(true);
                                g_ClientOptions->SaveToDragonAgeIni();
                                GUI::DragonAgeGUISystem* gui = static_cast<GUI::DragonAgeGUISystem*>(g_clientExoApp->guiSystem);
                                if (gui != 0) {
                                    PopupData pop;
                                    pop.first.SetStringId(0x71df0);
                                    *(unsigned char*)&pop.pad138 = false;
                                    pop.locs28[0].SetStringId(0x4f76b);
                                    ((ECBase::ECString*)&pop.slots[0])->Assign(L"GUI.DialogBoxClosed");
                                    gui->ShowPopup(&pop);
                                }
                            }
                        }
                    } else {
                        unkEC = unkDC ? false : response->status != 200;
                    }
                    responses->RemoveAt(idx);
                }
                idx = idx - 1;
            } while (idx >= 0);
        }
        dadm.HandleOfferResponses(responses);
        int countBefore = responses->InlineSize();
        offerMgr->ProcessResponses(responses);
        int countAfter = responses->InlineSize();
        if (countBefore != countAfter && g_clientExoApp->GetModule() == 0) {
            UnlockPendingErfSources();
        }
        unsigned int responseIndex = 0;
        unsigned int responseCount = responses->GetCount();
        if (responseCount > 0) {
            do {
                responseIndex = responseIndex + 1;
                responseCount = responses->GetCount();
            } while (responseIndex < responseCount);
        }
        responses->Clear(false);
    }
}

// FUNCTION: 0x00489E20
bool OnlineFeatures::DefineProfileFields(Gff4::RootedFile* file)
{
    Gff4::FileArgument argument = { file };
    unsigned int profile = (unsigned int)Gff4::DefineSaveprofileProfileStruct(this, argument);
    unsigned int addin = (unsigned int)Gff4::DefineSaveprofileAddinStruct(this, argument);
    unsigned int offer = (unsigned int)Gff4::DefineSaveprofileOfferStruct(this, argument);
    Gff4::Template t(0);
    Gff4::AddProfileTemplateField(t, 0x6592, 0xe);
    Gff4::AddProfileTemplateField(t, 0x6590, 5);
    Gff4::AddProfileTemplateField(t, 0x6591, 5);
    Gff4::AddProfileTemplateField(t, 0x6593, profile | 0xc0000000);
    Gff4::AddProfileTemplateField(t, 0x65f4, addin | 0xc0000000);
    Gff4::AddProfileTemplateField(t, 0x65f5, offer | 0xc0000000);
    file->DefineRootTemplate(&t);
    return file->CommitRootBlock();
}

// FUNCTION: 0x0048A770
bool OnlineFeatures::SelectProfileForAccount()
{
    if (strB.EqualsNoCase(L"default") != 1) {
        if (!(strB == strA)) {
            LoadOrCreateProfile();
            ResetAchievements();
            if (file6F10 != 0) {
                Gff4::BlockRef root = file6F10->GetRootRef();
                if (root.block != 0) {
                    ECBase::ECString copy(strB);
                    if (LoadProfile(&root, &strA, 0)) {
                        strB = copy;
                        return true;
                    }
                    AddProfileAccount(&root, &strA);
                    return true;
                }
            }
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x0048B940
void OnlineFeatures::Login()
{
    if (unkDC == 1) {
        if (unkDD != 0) return;
        if (str6BE8.size() == 0) {
            if (strA.size() < 6 || strA.size() > 0x40 || str6BB0.size() == 0) goto fail;
            if ((int)strA.find_first_of(DAT_00AEB524, 0) < 0) goto fail;
            if ((int)strA.find_first_of(DAT_00AEB520, 0) >= 0) goto success;
        fail:
            {
                attr74.Set(false);
                if (g_clientExoApp != 0) {
                    IGUISystem* gs = g_clientExoApp->guiSystem;
                    if (gs != 0) {
                        GUI::GUILogin* login = static_cast<GUI::GUILogin*>(gs->Scene(0x27));
                        if (login != 0) {
                            login->ShowErrorResult(0x7a, 0, 0);
                            return;
                        }
                    }
                }
            }
        success:
            SelectProfileForAccount();
            FeslLogoutTarget* p = (FeslLogoutTarget*)FUN_0041E260();
            p->vf50(strA.ToNarrow().c_str(), str6BB0.ToNarrow().c_str(), true);
        } else {
            FeslLogoutTarget* p = (FeslLogoutTarget*)FUN_0041E260();
            p->vf4C(str6BE8.ToNarrow().c_str());
        }
    } else {
        unkE3 = 1;
        unkE4 = 1;
        BeginConnect();
    }
}

// FUNCTION: 0x0048BB70
void OnlineFeatures::Logout()
{
    if (unkDD != 0) {
        LoadOrCreateProfile();
        ECBase::ECString name("");
        SendOnlineTelemetry(0x47414d45, 0x4c4f474f, &name, 0);
        FUN_0042EBD0();
        if (httpManager != 0) {
            httpManager->queue.Clear(false);
            httpManager->Abort();
        }
        if (lockerManager != 0) {
            int v = lockerManager->unk20;
            if (v != 0) {
                DirtySDK::LockerApiAbort(v);
            }
            lockerManager->Disconnect();
        }
        GUI::GUILogin* login = static_cast<GUI::GUILogin*>(g_clientExoApp->guiSystem->Scene(0x27));
        if (login != 0) {
            login->ResetAccountCreationChoices();
        }
        FeslLogoutTarget* p = (FeslLogoutTarget*)FUN_0041E260();
        if (p != 0) {
            p->vf60(5, "Logout");
        }
        SetCurrentAccountName(g_emptyString);
        if (g_ClientOptions != 0) {
            g_ClientOptions->attr230.Set(false);
        }
        SaveLogin();
        LockerManager* lm = lockerManager;
        if (lm != 0) {
            lm->~LockerManager();
            ::operator delete(lm);
            lockerManager = 0;
        }
        unkE3 = 0;
    } else {
        FeslLogoutTarget* p = (FeslLogoutTarget*)FUN_0041E260();
        p->vf2C();
    }
}

inline Fesl::FeslDate::~FeslDate() {}

// FUNCTION: 0x0048BD00
bool OnlineFeatures::CreateAccount(ECBase::ECString a, ECBase::ECString b, int day, char month, int year,
                                   ECBase::ECString c, ECBase::ECString d, int flag1, int flag2)
{
    if (!unkDC) {
        IGUISystem* gui;
        if (g_clientExoApp && (gui = g_clientExoApp->guiSystem)) {
            GUI::GUILogin* login = static_cast<GUI::GUILogin*>(gui->Scene(0x27));
            if (login) login->HandleLoginState(7);
        }
        return false;
    }

    Fesl::FeslDate date;
    int m = month;
    int dday = day;
    int y = year;
    date.SetDate(m, dday, y);
    strA = a;
    attrA4.Set(strA);

    FUN_004313C0_Fields fields(a.ToNarrow().c_str(), b.ToNarrow().c_str(),
                               &date, "", c.ToNarrow().c_str(), "",
                               (char)flag1, (char)flag2);
    fields.FUN_004316E0(d.ToNarrow().c_str());

    IGUISystem* gui;
    if (g_clientExoApp && (gui = g_clientExoApp->guiSystem))
        gui->ShowScene(0x31);
    SelectProfileForAccount();
    if (FUN_0041E260()) {
        void* connection = FUN_0041E260();
        (*(CreateAccountCallback*)(*(char**)connection + 0x34))(connection, &fields, true);
    }
    return false;
}

// FUNCTION: 0x0048C590
void OnlineFeatures::LogoutByPlayer()
{
    unkE4 = 1;
    Logout();
}

// FUNCTION: 0x0048C5A0
void OnlineFeatures::OnConnected()
{
    unkDC = 1;
    unkEC = 0;
    unkE8 = 0;
    attr84.Set(true);
    attr74.Set(false);
    if (unkE3 == 1) {
        Login();
    }
    if (unkE5 != 0) {
        unkE5 = 0;
        BeginAccountCreationFlow();
    }
}

// FUNCTION: 0x0048C610
void OnlineFeatures::OnAchievementListReceived(void* listPtr, int result, int unused)
{
    FeslAchListRecv* list = (FeslAchListRecv*)listPtr;
    if (result == 0 && list != 0) {
        int i = 0;
        int count = list->GetCount();
        if (count > 0) {
            do {
                FeslAchListEntry* entry = list->GetEntry(i);
                if (entry != 0) {
                    ECBase::ECString nameW(entry->GetName());
                    ECBase::ECString valueW(entry->GetValue());
                    if (valueW == L"default" && g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0) {
                        unsigned int j = 0;
                        ECBase::ECDynArray<Achievement>* arr = &vec6EF0;
                        while (j < arr->InlineSize()) {
                            if (static_cast<Achievement*>(arr->At(j))->str00 == nameW) {
                                __int64 t;
                                _time64(&t);
                                DateTimeLocalization::FormatDate(t, &static_cast<Achievement*>(arr->At(j))->strD4);
                                if (unkDE != 0) {
                                    static_cast<Achievement*>(arr->At(j))->unk10E = 1;
                                }
                                int idx = (int)j;
                                vec6B80.push_back(idx);
                            }
                            ++j;
                        }
                    }
                }
                ++i;
            } while (i < list->GetCount());
        }
        if (list->GetCount() > 0) {
            LoadOrCreateProfile();
        }
    } else {
        ECBase::ECString err = GetFeslErrorText(result, 0, 0);
    }
}

// FUNCTION: 0x0048C9B0
void OnlineFeatures::CancelLogin()
{
    unkE4 = 1;
    unkE5 = 1;
    Logout();
}

// FUNCTION: 0x0048D090
Messages::ClassInfo* OnlineFeatures::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0048EC80
OnlineFeatures::OnlineFeatures(const OnlineFeatures& other)
    : SmartData::SmartObject(other),
      unk60(other.unk60), unk61(other.unk61), unk62(other.unk62),
      attr64(other.attr64), attr74(other.attr74), attr84(other.attr84), attr94(other.attr94),
      attrA4(other.attrA4), attrCC(other.attrCC),
      unkDC(other.unkDC), unkDD(other.unkDD), unkDE(other.unkDE), unkDF(other.unkDF),
      unkE0(other.unkE0), unkE1(other.unkE1), unkE2(other.unkE2), unkE3(other.unkE3),
      unkE4(other.unkE4), unkE5(other.unkE5), unkE6(other.unkE6),
      unkE8(other.unkE8), unkEC(other.unkEC), unkED(other.unkED),
      textTable(other.textTable),
      vec11C(other.vec11C), vec12C(other.vec12C),
      unk13C(other.unk13C),
      definitions(other.definitions),
      vec6B80(other.vec6B80),
      unk6B90(other.unk6B90),
      strA(other.strA), str6BB0(other.str6BB0), str6BCC(other.str6BCC), str6BE8(other.str6BE8),
      accountName2(other.accountName2), str6C20(other.str6C20), strB(other.strB), str6C58(other.str6C58),
      str6C74(other.str6C74),
      vec6C90(other.vec6C90),
      unk6CA0(other.unk6CA0),
      p6CE0(other.p6CE0), p6CE4(other.p6CE4),
      vec6CE8(other.vec6CE8), vec6CF8(other.vec6CF8),
      unk6D08(other.unk6D08), p6D0C(other.p6D0C), p6D10(other.p6D10), p6D14(other.p6D14),
      lockerManager(other.lockerManager), offerMgr(other.offerMgr),
      contentManager(other.contentManager), contentManager2(other.contentManager2),
      httpManager(other.httpManager),
      dadm(other.dadm),
      p6EE8(other.p6EE8), unk6EEC(other.unk6EEC),
      vec6EF0(other.vec6EF0), vec6F00(other.vec6F00),
      file6F10(other.file6F10)
{
}

// FUNCTION: 0x0048F190
OnlineFeatures* OnlineFeatures::Clone()
{
    return new OnlineFeatures(*this);
}

// FUNCTION: 0x004A9510
void OnlineFeatures::RequestWalletBalance()
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        if (f->offerMgr != 0) {
            EclipseGame::Get()->GetOnlineFeatures()->offerMgr->RequestWalletBalance();
            return;
        }
    }
}

// FUNCTION: 0x004B1C80
ECBase::ECString OnlineFeatures::GetSku()
{
    return str6C74;
}

// FUNCTION: 0x004E2AC0
int OnlineFeatures::QueueLockerUpload(LockerUploadRequest req)
{
    if (unkDE != 0 && lockerManager != 0) {
        return lockerManager->QueueUpload(req);
    }
    return -1;
}
