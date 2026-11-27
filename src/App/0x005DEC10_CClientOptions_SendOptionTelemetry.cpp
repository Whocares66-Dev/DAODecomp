#include "CClientOptions.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "Stub.h"

extern CClientOptions* g_ClientOptionsSaved;

class OptionText {
    wchar_t data[14];
public:
    __forceinline OptionText(SmartData::IAttribute* attr) { attr->GetText(this); }
    __forceinline ~OptionText() { reinterpret_cast<ECBase::ECString*>(this)->~ECString(); }
    __forceinline ECBase::ECString* Ptr() { return reinterpret_cast<ECBase::ECString*>(this); }
    __forceinline const wchar_t* c_str() const { return reinterpret_cast<const ECBase::ECString*>(this)->c_str(); }
};

// FUNCTION: 0x005DEC10
void CClientOptions::SendOptionTelemetry(unsigned int tab, ECBase::ECString* name, unsigned int id)
{
    SmartData::IAttribute* tabAttr = reinterpret_cast<SmartData::IAttribute*>((char*)(*tabs.GetOrDefault(tab)) + 0x1c);
    if ((unsigned char)tabAttr->HasMember(tabAttr->GetMemberId(name)) != 0) {
        SmartData::IAttribute* curTab = reinterpret_cast<SmartData::IAttribute*>((char*)(*tabs.GetOrDefault(tab)) + 0x1c);
        OptionText current(static_cast<SmartData::IAttribute*>(
            reinterpret_cast<Stub*>(curTab)->CallVirtualSlot0(curTab->GetMemberId(name))));
        SmartData::IAttribute* savedTab = reinterpret_cast<SmartData::IAttribute*>((char*)(*g_ClientOptionsSaved->tabs.GetOrDefault(tab)) + 0x1c);
        OptionText saved(static_cast<SmartData::IAttribute*>(
            reinterpret_cast<Stub*>(savedTab)->CallVirtualSlot0(savedTab->GetMemberId(name))));
        if (current.Ptr()->operator!=(saved.Ptr())) {
            ECBase::ECString message;
            ECBase::ECString::Format(&message, L"%u/%s", id, current.c_str());
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'HOPN', &message, 0);
        }
    }
}
