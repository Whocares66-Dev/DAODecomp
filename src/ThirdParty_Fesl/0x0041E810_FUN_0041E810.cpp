namespace DirtySDK { void NetCritEnter(void* p); }
// FUNCTION: 0x0041E810
void __fastcall FUN_0041E810(void* param) {
    DirtySDK::NetCritEnter(*(void**)((char*)param + 4));
}
