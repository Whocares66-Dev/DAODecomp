// Candidate for 0x004452F0 DirtySDK::TelemApiStart. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace DirtySDK {
void DirtyMemGroupEnter(int);
void DirtyMemGroupLeave();
void* ProtoAriesCreate(int);
struct TelemApi { void* proto; int memGroup; char pad[0x88]; int active; };

// FUNCTION: 0x004452F0
int TelemApiStart(TelemApi* api) {
    DirtyMemGroupEnter(api->memGroup);
    api->proto = ProtoAriesCreate(0x2000);
    DirtyMemGroupLeave();
    if (api->proto == 0) return 0;
    api->active = 1;
    return 1;
}
}
