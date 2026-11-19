class EffectsManager {
public:
    int RemoveVisualEffect(int, int);
    int RemoveInteractiveMarker(int a0, int a1);
};
// FUNCTION: 0x007A0200
int EffectsManager::RemoveInteractiveMarker(int a0, int a1)
{
    return RemoveVisualEffect(a0, a1);
}
