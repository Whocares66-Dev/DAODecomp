namespace Physics {
class PhysicsManager {
public:
    char pad0[0x80];
    bool unk80;
    bool IsDebugVisualizationEnabled();
};
}
// FUNCTION: 0x00818C90
bool Physics::PhysicsManager::IsDebugVisualizationEnabled()
{
    return unk80;
}
