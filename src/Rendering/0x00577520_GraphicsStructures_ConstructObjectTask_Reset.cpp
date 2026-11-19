namespace GraphicsStructures {

class ObjectParams {
public:
    void* operator=(void* source);
    int pad0[35];
};

class ConstructObjectTask {
public:
    void Reset(void* event, void* params, int word, int pool);
    int pad0[7];
    void* unk1C;
    ObjectParams unk20;
    int unkAC;
    int unkB0;
};

}

// FUNCTION: 0x00577520
void GraphicsStructures::ConstructObjectTask::Reset(void* event, void* params, int word, int pool)
{
    unk1C = event;
    unkAC = word;
    unkB0 = pool;
    unk20.operator=(params);
}
