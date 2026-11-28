class GSemaphore
{
  public:
    bool ReleaseSemaphore(int value);
};

class GSemaphoreWaitableIncrement
{
  public:
    int pad0;
    GSemaphore *semaphore;
    int value;
    bool vfunction5_for_GAcquireInterface();
};

// FUNCTION: 0x00417A50
bool GSemaphoreWaitableIncrement::vfunction5_for_GAcquireInterface()
{
    if (semaphore == 0)
        return false;
    return semaphore->ReleaseSemaphore(value);
}
