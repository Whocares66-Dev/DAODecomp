#pragma once
// GFxLoadQueueEntryMT_LoadCSS: 0x1C bytes (the allocation at 0x00954168 pushes
// 0x1C before the constructor 0x00953EF0). RTTI bases: GFxLoadQueueEntryMT
// (+0), GNewOverrideBase. The constructor calls the base constructor 0x0094D3D0
// with its two arguments, stores the vftable 0x00B4C770 and zeroes +0x14 and
// +0x18. Vftable 3 slots: 0 the deleting destructor 0x00955320, 1 Run
// 0x0094FA50 (the base's slot is _purecall), 2 0x004137C0 (Stub::ReturnTrue,
// the base's).
#include "GFxLoadQueueEntryMT.h"

class GFxLoadQueueEntryMT_LoadCSS : public GFxLoadQueueEntryMT
{
  public:
    GFxLoadQueueEntryMT_LoadCSS(LoadRequest *entry,
                                GFxMovieRoot *movie); // 0x00953EF0
    virtual ~GFxLoadQueueEntryMT_LoadCSS() throw();   // slot 0, 0x00955320
    virtual bool Run();                               // slot 1, 0x0094FA50

    void *field_0x14; // +0x14: zeroed by the constructor; Run passes it to
                      // 0x0094FA40
    void *field_0x18; // +0x18: zeroed by the constructor; an object released
                      // through the function at index 1 of the table at its +8
};
typedef char GFxLoadQueueEntryMT_LoadCSS_size[sizeof(GFxLoadQueueEntryMT_LoadCSS) == 0x1C ? 1 : -1];
