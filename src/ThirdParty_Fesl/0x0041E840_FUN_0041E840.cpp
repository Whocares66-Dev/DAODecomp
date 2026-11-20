namespace DirtySDK {
    void NetCritLeave(void* crit);
}

// FUNCTION: 0x0041E840
void __fastcall FUN_0041E840(void* self) {
    DirtySDK::NetCritLeave(*(void**)((char*)self + 4));
}
