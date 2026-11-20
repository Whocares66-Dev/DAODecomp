struct FeslObject {
    int pad[36];
    int unk90;
    int unk94;
    void FUN_00420B10(int first, int second);
};

// FUNCTION: 0x00420B10
void FeslObject::FUN_00420B10(int first, int second)
{
    if (!(unk90 | unk94)) {
        unk90 = first;
        unk94 = second;
    }
}
