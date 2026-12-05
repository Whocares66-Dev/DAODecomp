#include "PCH/GUIPCH.h"
#include "TestMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo TestMessage::s_classInfo = {-1, 0};
unsigned int TestMessage::GetType::s_guard;

// From src/Messaging/0x0072A2C0_TestMessage_Create.cpp
// FUNCTION: 0x0072A2C0
void *TestMessage::Create()
{
    TestMessage *p = new TestMessage();
    return p;
}

// From src/Messaging/0x0072A340_TestMessage_GetType.cpp
// FUNCTION: 0x0072A340
void *TestMessage::GetType()
{
    if ((TestMessage::GetType::s_guard & 1) == 0)
    {
        TestMessage::GetType::s_guard = TestMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0072A370_TestMessage_Clone.cpp
// FUNCTION: 0x0072A370
void *TestMessage::Clone()
{
    TestMessage *p = new TestMessage(*this);
    return p;
}

// From src/Messaging/0x0072A3E0_TestMessage_InitType.cpp
// FUNCTION: 0x0072A3E0
void TestMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0072A400_TestMessage_GetName.cpp
// FUNCTION: 0x0072A400
void *TestMessage::GetName()
{
    static ECBase::ECString s_name(L"TestMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void TestMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&value);
}
