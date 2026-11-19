class OfferManager {
public:
    char pad0[0x70];
    int unk70;
    int* GetOfferList();
};
// FUNCTION: 0x00497B60
int* OfferManager::GetOfferList()
{
    return &unk70;
}
