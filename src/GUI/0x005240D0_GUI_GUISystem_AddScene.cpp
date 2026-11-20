namespace GUI {
    class GUIScene;
    class GUISystem;
}

namespace std {
    template<class K, class V>
    class map {
    public:
        int unk0;
        void* head;
        int unk8;
        void* find(void* out, const K* key);
        void FUN_00842950(void* out, void* pair);
    };
}

void _invalid_parameter_noinfo();

namespace GUI {

struct SceneIter {
    void* node;
    void* second;
};

class GUIScene {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    int pad0[(0xb8 - 4) / 4];
    GUI::GUISystem* owner;
};

class GUISystem {
public:
    int pad0[0x58 / 4];
    std::map<int, GUIScene*> scenes;
    void AddScene(int id, GUIScene* scene);
};

}

// FUNCTION: 0x005240D0
void GUI::GUISystem::AddScene(int id, GUIScene* scene)
{
    std::map<int, GUIScene*>& m = scenes;
    void* head = m.head;
    SceneIter it;
    SceneIter* p = (SceneIter*)m.find(&it, &id);
    if (p->node == 0 || p->node != &m) {
        _invalid_parameter_noinfo();
    }
    if (p->second == head) {
        struct Pair { int key; GUIScene* value; };
        Pair* pair = (Pair*)&it;
        pair->key = id;
        pair->value = scene;
        int out[3];
        scenes.FUN_00842950(out, pair);
        scene->owner = this;
        scene->vf08();
    }
}
