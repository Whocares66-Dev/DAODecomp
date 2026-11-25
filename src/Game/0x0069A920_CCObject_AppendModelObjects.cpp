// Candidate for 0x0069A920 CCObject::AppendModelObjects.

#include "CCObject.h"

// FUNCTION: 0x0069A920
void CCObject::AppendModelObjects(std::vector<unsigned int>* outVector)
{
    if (CCObject::GetModelObject())
    {
        unsigned int id = (unsigned int)CCObject::GetModelObject();
        outVector->push_back(id);
    }
}
