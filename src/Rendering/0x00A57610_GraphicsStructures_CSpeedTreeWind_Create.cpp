namespace GraphicsStructures {
class CSpeedTreeWind {
public:
    int pad0[0xe0 / 4];
    CSpeedTreeWind(int count);
    static void* Create(void* arg);
};
}

// FUNCTION: 0x00A57610
void* GraphicsStructures::CSpeedTreeWind::Create(void* arg)
{
    return new CSpeedTreeWind((int)arg);
}
