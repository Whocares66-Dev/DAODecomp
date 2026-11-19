struct CommandPool {
    void Release(void* command);
    static void __stdcall ReleaseCommand(void* command);
};

struct PoolOwner {
    int unk0;
    CommandPool pool;
};

struct ServiceHolder {
    char pad0[0x6c];
    PoolOwner* owner;
};

struct ClientExoApp {
    char pad0[0x1ac];
    ServiceHolder* holder;
};

extern ClientExoApp* g_clientExoApp;

// FUNCTION: 0x0066E3A0
void __stdcall CommandPool::ReleaseCommand(void* command)
{
    if (*(int*)command != 0) {
        ServiceHolder* h = g_clientExoApp->holder;
        h->owner->pool.Release(command);
        return;
    }
}
