namespace ECResMan {
class ErfSource {
public:
    ErfSource(void* name, unsigned int arg2, unsigned int arg3);
    static void* __stdcall Create(void* a, void* b, void* c, void* d, void* e);
    char pad0[0xd0];
};
}

// FUNCTION: 0x004D1B00
void* __stdcall ECResMan::ErfSource::Create(void* a, void* b, void* c, void* d, void* e)
{
    return new ECResMan::ErfSource(a, (unsigned int)b, (unsigned int)e);
}
