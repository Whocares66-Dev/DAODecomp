class VfxManager {
public:
    void* Find(unsigned int id);
    void StopEffect(void* effect, bool flag);
    void Remove(unsigned int id, bool flag);
};

// FUNCTION: 0x0079EAE0
void VfxManager::Remove(unsigned int id, bool flag)
{
    void* effect = Find(id);
    StopEffect(effect, flag);
}
