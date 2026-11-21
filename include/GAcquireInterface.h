#pragma once

#include <windows.h>

class GWaitable;

class GAcquireInterface {
public:
    virtual ~GAcquireInterface() {}
    virtual bool TryAcquire();  /* new slot 1, not yet matched, named after GEvent::TryAcquire */
    virtual bool CanAcquire();
    virtual bool TryAcquireCommit();  /* new slot 3, not yet matched, named after GEvent::TryAcquireCommit */
    virtual bool TryAcquireCancel();  /* new slot 4, not yet matched, named after GMutex::TryAcquireCancel */
    static bool AcquireMultipleObjects(GWaitable**, unsigned, unsigned);
    static int AcquireOneOfMultipleObjects(GWaitable**, unsigned, unsigned);
    void FUN_004181B0();
    static int vftable;
    static void FUN_00AD52C0();
};

