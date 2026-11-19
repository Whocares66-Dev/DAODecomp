// Candidate for 0x00527080 Messages::GFxValueDataStream::SetValues.

namespace Messages {
class GFxValueDataStream {
public:
    char pad0[4];
    void* values;
    unsigned int count;
    unsigned int unk0C;
    void SetValues(void* values, unsigned int count);
};
}

// FUNCTION: 0x00527080
void Messages::GFxValueDataStream::SetValues(void* values, unsigned int count)
{
    this->values = values;
    this->count = count;
    this->unk0C = 0;
}
