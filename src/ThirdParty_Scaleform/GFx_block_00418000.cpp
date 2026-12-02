// Stand-in for the array's base: Resize lives here (GArrayDataBase<?>::Resize).
class GArrayDataBase
{
  public:
    void Resize(unsigned int newSize);
};

// Array of 4-byte elements: data pointer at +0, count at +4.
class GArrayStub : public GArrayDataBase
{
  public:
    unsigned int *data;
    unsigned int count;
    // Copies the elements of another array of 4-byte values into this one
    // (resizing first).
    void Assign(const GArrayStub *other);
};

// From src/ThirdParty_Scaleform/0x00419CC0_FUN_00419CC0.cpp
// FUNCTION: 0x00419CC0
void GArrayStub::Assign(const GArrayStub *other)
{
    Resize(other->count);
    for (unsigned int i = 0; i < count; i++)
    {
        data[i] = other->data[i];
    }
}
