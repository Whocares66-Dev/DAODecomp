#pragma once
class CClientExoApp;

#include "Multithreading/Task.h"

#include "ECBase/ECString.h"

class AddressTranslationTask : public Multithreading::Task
{
  public:
    // The destructor is the implicit one (slot 0, 0x00A41640)
    virtual int Execute(float unused); // override slot 2, matched, 0x00A41560
    AddressTranslationTask(CClientExoApp *owner,
                           const ECBase::PoolCharString &hostName); // 0x00A415C0
    CClientExoApp *holder18;                                        // +0x18
    ECBase::PoolCharString hostName; // +0x1C (narrow host name, ECString::ToNarrow 0x004C3AE0)
};
