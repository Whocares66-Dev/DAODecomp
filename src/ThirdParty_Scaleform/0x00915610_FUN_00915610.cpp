class GLock { public: void Lock(); void Unlock(); };
class GFxSharedStateImpl {
public:
    int pad[4];
    int unk10;
    GLock lock;
    void FUN_00915500(unsigned*);
    void FUN_009155A0(void**);
    void FUN_00915610(unsigned, void*);
};

// Updates or removes a shared state while holding its lock.
// FUNCTION: 0x00915610
void GFxSharedStateImpl::FUN_00915610(unsigned key, void* value) {
    lock.Lock();
    void* saved = value;
    if (value) {
        void (**table)() = *(void (***)())((char*)value + 8);
        ((void (__thiscall *)(void*))table[0])(saved);
        void* temporary = saved;
        ((GFxSharedStateImpl*)&unk10)->FUN_009155A0(&temporary);
        table = *(void (***)())((char*)saved + 8);
        ((void (__fastcall *)(void*, int))table[1])(saved, 0);
    } else {
        ((GFxSharedStateImpl*)&unk10)->FUN_00915500(&key);
    }
    lock.Unlock();
}

