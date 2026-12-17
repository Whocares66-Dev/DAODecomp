#pragma once

class ServiceHubImpl;

namespace Fesl
{

class AccountService;
class AchievementManager;
class ChunkService;
class ManagerBase;
class RankingService;
class TelemetryManagerImpl;
class TxnService;
class UserManager;
class TitleParametersImpl;
struct DomainPartition;

// Abstract base of ::ServiceHubImpl, vftable 0x00AE1710 (24 slots). The destructor is
// the only concrete slot.
class ServiceHub
{
  public:
    // Inlined into ::ServiceHubImpl's destructor (0x0042F830); the scalar deleting destructor 0x0041CB50 is emitted
    // with it.
    virtual ~ServiceHub()
    {
    }
    virtual AccountService *GetService0() = 0;
    virtual TxnService *GetService8() = 0;
    virtual TxnService *GetService3() = 0;
    virtual TxnService *GetService10() = 0;
    virtual void *GetService11() = 0;
    virtual ChunkService *GetService4() = 0;
    virtual RankingService *GetService16() = 0;
    virtual TxnService *GetService17() = 0;
    virtual TxnService *GetService9() = 0;
    virtual TxnService *GetService15() = 0;
    virtual TxnService *GetService7() = 0;
    virtual ManagerBase *GetManager3() = 0;
    virtual ManagerBase *GetManager4() = 0;
    virtual ManagerBase *GetManager6() = 0;
    virtual AchievementManager *GetManager0() = 0;
    virtual TelemetryManagerImpl *GetManager7() = 0;
    virtual ManagerBase *GetManager1() = 0;
    virtual UserManager *GetManager5() = 0;
    virtual ManagerBase *GetManager8() = 0;
    virtual ManagerBase *GetManager2() = 0;
    virtual DomainPartition *GetDomainPartition() = 0;
    virtual TitleParametersImpl *GetTitleParameters() = 0;
    virtual void RemoveRegistrations(int value) = 0; // slot 23 (::ServiceHubImpl: 0x00430B70)
};

} // namespace Fesl
