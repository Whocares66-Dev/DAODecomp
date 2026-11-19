class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ItemMove {
public:
    ~ItemMove() throw();
};

class ItemPossessor {
public:
    void MoveItemIn(ItemMove* out, void* item);
};

class CCObject {
public:
    void EventHandler(int type, int a, int b, int c, int d);
};

class CCPlaceable {
public:
    char pad0[0x440];
    ItemPossessor possessor;
    void EventHandler(int type, int a, int b, int c, int d);
};

// FUNCTION: 0x0074D030
void CCPlaceable::EventHandler(int type, int a, int b, int c, int d)
{
    if (type == 0x19) {
        void* item = g_clientExoApp->GetItemById(a);
        if (item != 0) {
            int buf[0x60 / 4];
            ItemMove* move = (ItemMove*)buf;
            possessor.MoveItemIn(move, item);
            move->~ItemMove();
            return;
        }
    }
    else {
        ((CCObject*)this)->EventHandler(type, a, b, c, d);
    }
}
