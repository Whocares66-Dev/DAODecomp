namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    static GraphicsStructuresManager* s_instance;
    static void Destroy();
};
}

// FUNCTION: 0x00572510
void __cdecl GraphicsStructures::GraphicsStructuresManager::Destroy(void)
{
    if (s_instance != 0) {
        delete s_instance;
        s_instance = 0;
    }
}
