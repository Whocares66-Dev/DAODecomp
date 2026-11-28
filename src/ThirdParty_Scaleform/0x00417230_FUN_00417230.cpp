class GSemaphore
{
  public:
    bool ObtainSemaphore(int value, int timeout);
};
class GSemaphoreWaitableIncrement
{
  public:
    int unk0;
    GSemaphore *semaphore;
    int increment;
    bool vfunction3_for_GAcquireInterface();
};

// FUNCTION: 0x00417230
bool GSemaphoreWaitableIncrement::vfunction3_for_GAcquireInterface()
{
    if (semaphore == 0)
        return false;
    return semaphore->ObtainSemaphore(increment, 0);
}
