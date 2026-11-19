namespace GraphicsStructures {
class RemoteMaterial {
public:
    char pad0[0x2c];
    float fresnelFalloff;         // +0x2C
    bool invertFresnel;           // +0x30
    float alpha;                  // +0x34
    void* GetChannelField(int id);
};
}

// FUNCTION: 0x00542630
void* GraphicsStructures::RemoteMaterial::GetChannelField(int id)
{
    void* result = 0;
    switch (id) {
    case 0x21:
        return this;
    case 0x22:
        return &this->fresnelFalloff;
    case 0x23:
        result = &this->alpha;
        break;
    }
    return result;
}
