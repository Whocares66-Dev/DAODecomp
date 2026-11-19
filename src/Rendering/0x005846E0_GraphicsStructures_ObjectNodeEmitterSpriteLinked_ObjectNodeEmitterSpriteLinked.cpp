namespace GraphicsStructures {

class SpriteParticle;

class ObjectNodeBase0 {
public:
    virtual ~ObjectNodeBase0() {}
    virtual void Notify0();
};

class IfaceAt4 {
public:
    virtual void Notify4();
};

class IfaceAt8 {
public:
    virtual void Notify8();
};

class IfaceAtC {
public:
    virtual void NotifyC();
};

class ObjectNode : public ObjectNodeBase0, public IfaceAt4, public IfaceAt8, public IfaceAtC {
public:
    virtual ~ObjectNode();
    void ReleaseDrawBatch();
};

class ObjectNodeEmitterSprite : public ObjectNode {
public:
    virtual ~ObjectNodeEmitterSprite();
private:
    int pad0[(0x180 - 0x10) / 4];
};

class IfaceAt180 {
public:
    virtual void Notify180();
};

template<class T>
class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite, public IfaceAt180 {
public:
    virtual ~ObjectNodeEmitterSpriteLinked();
};

}

// FUNCTION: 0x005846E0
template<class T>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::~ObjectNodeEmitterSpriteLinked()
{
    ObjectNode::ReleaseDrawBatch();
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>;
