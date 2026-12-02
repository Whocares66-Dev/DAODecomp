#include "Console/Console.h"
#include "GraphicsStructures/Font.h"

template __declspec(noinline) bool std::vector<Console::ConsoleString *>::empty() const;

static __forceinline void BeginConsoleLines(Map<int, void *> &lines, Map<int, void *>::Iterator &it)
{
    if (lines.entries.size() == 0)
    {
        it.valid = false;
    }
    else
    {
        it.it = lines.entries.begin();
        it.valid = true;
    }
}

// FUNCTION: 0x00840C20
void Console::Console::GetLineScreenPosition(int *outX, int *outY, int mode, int index, float x)
{
    float left = x + 5.0;
    float y = 0.0f;
    switch (mode)
    {
    case 0:
        y = (float)static_cast<GraphicsStructures::Font *>(font)->GetGlyphBatch()->GetLineHeight() * index;
        break;
    case 1:
        y = (float)static_cast<GraphicsStructures::Font *>(font)->GetViewportHeight() -
            (float)static_cast<GraphicsStructures::Font *>(font)->GetGlyphBatch()->GetLineHeight() * (index + 1);
        break;
    }
    *outX = (unsigned)left;
    *outY = (unsigned)y;
}

// FUNCTION: 0x00841CC0
void Console::Console::DrawStrings()
{
    if (treeA.entries.size() == 0 && treeB.entries.size() == 0 && messages.empty() && isOpen == 0)
    {
        return;
    }
    static_cast<Graphics::IFont *>(font)->LockVertexBuffer();
    int x;
    int y;
    {
        Map<int, void *>::Iterator it;
        for (BeginConsoleLines(treeA, it); it.valid; treeA.Next(it))
        {
            int index = treeA.Key(it);
            ConsoleString *str = static_cast<ConsoleString *>(treeA.Value(it));
            if (str != 0)
            {
                GetLineScreenPosition(&x, &y, 0, index, 2.0f);
                static_cast<Graphics::IFont *>(font)->DrawText(str->GetText(), x, y,
                                                               reinterpret_cast<unsigned int>(str->GetColor()));
            }
        }
        for (treeB.Begin(it); it.valid; treeB.Next(it))
        {
            int index = treeB.Key(it);
            ConsoleString *str = static_cast<ConsoleString *>(treeB.Value(it));
            if (str != 0)
            {
                GetLineScreenPosition(&x, &y, 1, index, 2.0f);
                static_cast<Graphics::IFont *>(font)->DrawText(str->GetText(), x, y,
                                                               reinterpret_cast<unsigned int>(str->GetColor()));
            }
        }
    }
    for (unsigned int i = 0; i < messages.InlineSize(); ++i)
    {
        ConsoleString *str = messages[i];
        if (str != 0)
        {
            x = messagePositions[i]->x;
            y = messagePositions[i]->y;
            static_cast<Graphics::IFont *>(font)->DrawText(str->GetText(), x, y,
                                                           reinterpret_cast<unsigned int>(str->GetColor()));
        }
    }
    static_cast<Graphics::IFont *>(font)->Flush(reinterpret_cast<void *>(unk7C));
}
