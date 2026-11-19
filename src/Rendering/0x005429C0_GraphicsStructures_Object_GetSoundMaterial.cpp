namespace GraphicsStructures {
class Object {
public:
    bool GetSoundMaterial(int* outMaterial);
private:
    int pad0[0x2F0 / 4];
    int soundMaterial;
};
}

// FUNCTION: 0x005429C0
bool GraphicsStructures::Object::GetSoundMaterial(int* outMaterial)
{
    if (soundMaterial < 0)
        return false;
    *outMaterial = soundMaterial;
    return true;
}
