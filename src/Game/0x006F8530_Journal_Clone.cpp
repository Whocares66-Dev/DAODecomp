// Candidate for 0x006F8530 Journal::Clone. Check: python tools/daocheck.py <this file>

void* operator_new(unsigned int size);

class Journal {
public:
    Journal(const Journal& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~Journal();
    char pad0[0x1ec - 0x04];
};

// FUNCTION: 0x006F8530
void* Journal::Clone()
{
    return new Journal(*this);
}
