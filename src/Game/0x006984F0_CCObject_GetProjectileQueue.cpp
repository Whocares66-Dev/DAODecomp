namespace std {
template<class T> class list {
public:
    int pad[4];
    list(int);
    list() { this->list::list(0); }
    ~list();
};
}
class CCObject {
public:
    int pad0[0x57];
    std::list<unsigned int>* projectileQueue;
    void* GetProjectileQueue();
};
// FUNCTION: 0x006984F0
void* CCObject::GetProjectileQueue()
{
    if (!projectileQueue) {
        projectileQueue = new std::list<unsigned int>();
    }
    return projectileQueue;
}
