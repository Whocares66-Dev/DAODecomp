namespace Graphics {
class MaterialObjectInstance {
public:
    void SetParameter(void* name, void* value, int flags);
    void SetLightmapOffsetAndScale(void* value);
};
}

extern int DAT_00c303a4;

// FUNCTION: 0x004F4760
void Graphics::MaterialObjectInstance::SetLightmapOffsetAndScale(void* value)
{
    SetParameter((void*)&DAT_00c303a4, value, 0);
}
