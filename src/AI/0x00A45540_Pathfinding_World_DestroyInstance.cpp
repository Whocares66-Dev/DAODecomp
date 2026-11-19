namespace Pathfinding {

class World {
public:
    ~World();
    static World* s_instance;
    static void DestroyInstance();
};

}

// FUNCTION: 0x00A45540
void Pathfinding::World::DestroyInstance()
{
    if (s_instance != 0) {
        delete s_instance;
        s_instance = 0;
    }
}
