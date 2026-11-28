namespace Core
{
template <class T> class ListQueue
{
  public:
    int pad[4];
    ListQueue(int);
    ListQueue()
    {
        this->ListQueue::ListQueue(0);
    }
    ~ListQueue();
};
} // namespace Core
class CCObject
{
  public:
    int pad0[0x57];
    Core::ListQueue<unsigned int> *projectileQueue;
    void *GetProjectileQueue();
};
// FUNCTION: 0x006984F0
void *CCObject::GetProjectileQueue()
{
    if (!projectileQueue)
    {
        projectileQueue = new Core::ListQueue<unsigned int>();
    }
    return projectileQueue;
}
