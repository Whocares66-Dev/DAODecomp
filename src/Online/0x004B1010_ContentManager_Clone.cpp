void* operator_new(unsigned int size);

class ContentManager {
public:
    ContentManager(const ContentManager& other);
    void* Clone();
    int pad0[0x200 / 4];
};

// FUNCTION: 0x004B1010
void* ContentManager::Clone()
{
    return new ContentManager(*this);
}
