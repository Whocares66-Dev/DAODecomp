#pragma once
#include "ECBase/ECString.h"
#include "RimUnloadedMessage.h"
#include "ECBase/ECDynArray.h"
#include <windows.h>
#undef GetClassInfo
#undef RegisterClass
#include <LocString.h>
class Stub { public: Stub(); void ClearDword_0x0(); void* GetAddress_0xC(); };
class Resources { public: int value; Resources() { ((Stub*)this)->ClearDword_0x0(); } Resources(const Resources&); ~Resources(){Release();} void Release(); int State(); void* Data(); int Size(); Resources& operator=(const Resources&); static Resources Find(const ECBase::ECString&,unsigned); };
class TlkFile { public: void* data; int size; ECBase::ECString fileName; TlkFile(ECBase::ECString); void* FindString(unsigned); TlkFile* Create(ECBase::ECString); };
namespace Messages {
struct ClassNode { int unk0; void* parent; };
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone()=0; virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; static ClassNode s_classInfo; };
class Observer { public: virtual void OnNotify(void*)=0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: MessageObserver(); MessageObserver(const MessageObserver&); virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); static ClassNode s_classInfo; struct GetClassInfo { static int s_guard; }; };
namespace Private {
class MessageHandler { public: virtual ~MessageHandler() {} virtual bool Handle(void*,void*) = 0; };
template<class C,class M,bool (C::*F)(const M&)> class MemberFunctionMessageHandler : public MessageHandler { public: virtual bool Handle(void*,void*); void (C::*fn)(void*); MemberFunctionMessageHandler(void (C::*f)(void*)):fn(f){} };
}
}
class CTlkTable : public Messages::MessageObserver {
public:
 struct TlkEntry { TlkFile* file; Resources res; bool female; };
 struct ClassNode { int unk0; void* parent; }; struct GetClassInfo { static int s_guard; }; static ClassNode s_classInfo;
 CTlkTable(); CTlkTable(const CTlkTable&); virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~CTlkTable();
 bool GetString(unsigned,ECBase::ECString*,int); bool UnloadFile(const ECBase::ECString&); bool UnloadFile(void*);
 void HandleMessage_RimUnloadedMessage(void*); void RegisterHandler_RimUnloadedMessage(); bool HandleMessage(const RimLoadedMessage&); bool HandleMessage(const RimUnloadedMessage&); bool HandleMessage_RimLoadedMessage(void*); void RegisterHandler_RimLoadedMessage();
 bool LoadFile(const ECBase::ECString&,const ECBase::ECString&,bool); bool LoadTables(const ECBase::ECString&); bool LoadTables(void*); static void CreateGlobal(); void SetGender(bool);
 char unk1C; int unk20;
 // +0x24: RemoveAt 0x004E4B10, InsertAt 0x004E56E0, s_default 0x00C2C0D0 (ECDynArray<TlkEntry>)
 ECBase::ECDynArray<TlkEntry> entries;
};
