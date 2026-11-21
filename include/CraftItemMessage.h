#pragma once

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class CraftItemMessage : public Messages::Message {
public:
    CraftItemMessage() : Messages::Message() {
        recipeId = 0;
        objectId = 0;
    }
    CraftItemMessage(const CraftItemMessage& other) : Messages::Message(other) {
        recipeId = other.recipeId;
        objectId = other.objectId;
    }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
    unsigned int recipeId;
    unsigned int objectId;
};
