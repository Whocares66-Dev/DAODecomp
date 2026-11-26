namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static int s_instance;
    int Get();
};
}
// FUNCTION: 0x00572500
int GraphicsStructures::GraphicsStructuresManager::Get()
{
    return s_instance;
}
