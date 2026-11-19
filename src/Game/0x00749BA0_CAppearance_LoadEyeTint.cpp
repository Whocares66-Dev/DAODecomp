struct TintFile {
    bool LoadFromGdaRow(void* out, unsigned row, int tableId);
};

class CAppearance : public TintFile {
public:
    int pad0[12];
    unsigned eyesColor;
    bool LoadEyeTint(void* dest);
};

// FUNCTION: 0x00749BA0
bool CAppearance::LoadEyeTint(void* dest)
{
    return LoadFromGdaRow(dest, eyesColor, 0x53);
}
