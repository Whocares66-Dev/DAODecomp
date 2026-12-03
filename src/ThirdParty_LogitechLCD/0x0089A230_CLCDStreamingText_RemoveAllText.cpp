#include "CLCDStreamingText.h"

// FUNCTION: 0x0089A230
void CLCDStreamingText::RemoveAllText()
{
    std::list<CLCDBase *>::iterator i = m_Objects.begin();
    while (i != m_Objects.end())
    {
        delete *i;
        ++i;
    }
    m_Objects.erase(m_Objects.begin(), m_Objects.end());
}
