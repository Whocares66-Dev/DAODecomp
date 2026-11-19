// Candidate for 0x005D1FA0 CRoom::SetModelHandle.

class CRoom {
public:
    virtual ~CRoom() {}
    void SetModelHandle(unsigned int index, void* value);
    int pad0[0x324 / 4 - 1];   // +0x04 .. +0x323 (vftable pointer at +0 is implicit)
    void** modelHandles;       // +0x324
};

// FUNCTION: 0x005D1FA0
void CRoom::SetModelHandle(unsigned int index, void* value)
{
    modelHandles[index] = value;
}
