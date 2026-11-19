namespace ECResMan {
class ResMan {
public:
    ResMan();
    int pad0[0x4f];
};

class Manager {
public:
    static ResMan* s_manager;
};
}

ECResMan::ResMan* ECResMan::Manager::s_manager = 0;

// FUNCTION: 0x004C7990
ECResMan::ResMan* __cdecl Manager()
{
    if (ECResMan::Manager::s_manager == 0) {
        ECResMan::Manager::s_manager = new ECResMan::ResMan();
    }
    return ECResMan::Manager::s_manager;
}
