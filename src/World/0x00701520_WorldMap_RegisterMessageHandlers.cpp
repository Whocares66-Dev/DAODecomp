class MessageRegistry {
public:
    static void* Get();
};

class WorldMap {
public:
    void RegisterHandler_WorldMapClosedMessage();
    void RegisterHandler_WorldMapPreTransitionMessage();
    void RegisterHandler_WorldMapSwapMapsMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00701520
void WorldMap::RegisterMessageHandlers()
{
    WorldMap* self = (WorldMap*)MessageRegistry::Get();
    self->RegisterHandler_WorldMapClosedMessage();
    self = (WorldMap*)MessageRegistry::Get();
    self->RegisterHandler_WorldMapPreTransitionMessage();
    self = (WorldMap*)MessageRegistry::Get();
    self->RegisterHandler_WorldMapSwapMapsMessage();
}
