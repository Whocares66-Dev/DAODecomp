#pragma once

namespace Fesl
{
class ConnectionListener;
class FeslDateTime;
class AccountInfo;
class NameRequest;
class SessionSettings;

// The abstract connection interface (vftable 0x00AE4B88: 32 pure slots, then the scalar deleting destructor
// 0x004311A0, which frees with the global operator delete). ConnectionManagerImpl's destructor (0x004339F0) restores
// this table last.
class ConnectionManager
{
  public:
    ConnectionManager()
    {
    }
    virtual void AddConnectionListener(ConnectionListener *) = 0;
    virtual void RemoveConnectionListener(ConnectionListener *) = 0;
    virtual int GetConnectionState() const = 0;
    virtual int vf03() = 0;
    virtual void vf04(int value) = 0;
    virtual unsigned vf05() = 0;
    virtual void vf06(const SessionSettings *settings) = 0;
    virtual void vf07(const char *text) = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13(const AccountInfo *account, int flag) = 0;
    virtual void vf14() = 0;
    virtual void vf15(const char *value) = 0;
    virtual void vf16(const char *countryCode) = 0;
    virtual void vf17(bool value) = 0;
    virtual void vf18() = 0;
    virtual void vf19(const char *info) = 0;
    virtual void vf20(const char *nuid, const char *password, char encrypted) = 0;
    virtual void vf21(const NameRequest *request) = 0;
    virtual void vf22(const char *value) = 0;
    virtual void vf23(char *value) = 0;
    virtual void vf24(int category, const char *message) = 0;
    virtual void vf25(int a, int b, int c, int d) = 0;
    virtual char *vf26() = 0;
    virtual char *vf27() = 0;
    virtual FeslDateTime *GetServerTime() = 0;
    virtual FeslDateTime *GetLocalServerTime() = 0;
    virtual __int64 vf30() = 0;
    virtual char *vf31() = 0;
    virtual __forceinline ~ConnectionManager()
    {
    } // 0x004311A0 (scalar deleting)
};

} // namespace Fesl
