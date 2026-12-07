#pragma once
namespace Fesl { struct DomainPartition; }
namespace Fesl { class TxnService; }

class ServiceHubImpl;

namespace Fesl
{

class TitleParametersImpl;

// Abstract base of ::ServiceHubImpl, vftable 0x00AE1710 (24 slots). The destructor is
// the only concrete slot.
class ServiceHub
{
  public:
    // Inlined into ::ServiceHubImpl's destructor (0x0042F830); the scalar deleting destructor 0x0041CB50 is emitted
    // with it.
    virtual ~ServiceHub() throw()
    {
    }
    virtual void *GetService0() = 0;
    virtual void *GetService8() = 0;
    virtual void *GetService5() = 0;
    virtual Fesl::TxnService *GetService10() = 0;
    virtual void *GetService11() = 0;
    virtual void *GetService4() = 0;
    virtual void *GetService16() = 0;
    virtual void *GetService17() = 0;
    virtual void *GetService9() = 0;
    virtual void *GetService18() = 0;
    virtual void *GetService7() = 0;
    virtual void *GetManager3() = 0;
    virtual void *GetManager4() = 0;
    virtual void *GetManager6() = 0;
    virtual void *GetManager0() = 0;
    virtual void *GetManager7() = 0;
    virtual void *GetManager1() = 0;
    virtual void *GetManager5() = 0;
    virtual void *GetManager8() = 0;
    virtual void *GetManager2() = 0;
    virtual Fesl::DomainPartition * vf54() = 0;
    virtual TitleParametersImpl *GetTitleParameters() = 0;
    virtual void RemoveRegistrations(int value) = 0; // slot 23 (::ServiceHubImpl: 0x00430B70)
};

typedef char FeslUnknown_0041CB50_size[sizeof(ServiceHub) == 4 ? 1 : -1];

} // namespace Fesl
