class CGameEffect {
public:
    char pad0[0x40];
    int creatorId;
    void SetCreator(int id);
};

// FUNCTION: 0x00A65250
void CGameEffect::SetCreator(int id)
{
    creatorId = id;
}
