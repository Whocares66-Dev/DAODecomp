class SceneNode {
public:
    virtual void slot0();  virtual void slot1();  virtual void slot2();  virtual void slot3();
    virtual void slot4();  virtual void slot5();  virtual void slot6();  virtual void slot7();
    virtual void slot8();  virtual void slot9();  virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25();
    virtual int GetNodeKind();
    void* camera;   // 0x04
};

class Renderer {
public:
    static void* ResolveCamera(void* node);
};

// FUNCTION: 0x00459660
void* __cdecl Renderer::ResolveCamera(void* node)
{
    SceneNode* n = (SceneNode*)node;
    void* result = 0;
    if (n != 0) {
        if (n->GetNodeKind() != 0 && n->GetNodeKind() != 1) {
            if (n->GetNodeKind() == 2) {
                result = n->camera;
            }
        } else {
            result = n;
        }
    }
    return result;
}
