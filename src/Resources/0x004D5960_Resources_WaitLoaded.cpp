namespace Multithreading {
void Yield();
}

class Resources {
public:
    int State();
    void Release();
    static bool WaitLoaded(Resources* self);
};

// FUNCTION: 0x004D5960
bool Resources::WaitLoaded(Resources* self)
{
    int s = self->State();
    if (s == 1)
    {
        do
        {
            Multithreading::Yield();
            s = self->State();
        } while (s == 1);
    }
    if (s == 2)
        return true;
    self->Release();
    return false;
}
