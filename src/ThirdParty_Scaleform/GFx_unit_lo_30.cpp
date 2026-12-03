#include "gfx/GFxPlayerImpl.h"

// Updates viewport bounds, scale and transform.
// From src/ThirdParty_Scaleform/0x0094FB80_FUN_0094FB80.cpp
// FUNCTION: 0x0094FB80
void GFxMovieRoot::UpdateViewport()
{
    GRectF old = VisibleFrameRect;
    float oldtx = ViewOffsetX, oldty = ViewOffsetY, oldsx = ViewScaleX, oldsy = ViewScaleY, oldinv = PixelScale;
    if (pLevel0Def)
    {
        GRectF viewport;
        int ix = Viewport.Left;
        viewport.Left = PixelsToTwips<float>((float)ix);
        int iy = Viewport.Top;
        viewport.Top = PixelsToTwips<float>((float)iy);
        viewport.Right = PixelsToTwips<float>((float)(Viewport.Width + ix));
        viewport.Bottom = PixelsToTwips<float>((float)(Viewport.Height + iy));
        float width = viewport.Width(), height = viewport.Height();
        GFxMovieDataDef::LoadTaskData *rect = pLevel0Def->GetDataDef()->pData;
        GRectF movie;
        movie.Left = rect->Header.FrameRect.Left;
        movie.Right = rect->Header.FrameRect.Right;
        float rw = movie.Width();
        movie.Top = rect->Header.FrameRect.Top;
        movie.Bottom = rect->Header.FrameRect.Bottom;
        float rh = movie.Height();
        switch (ViewScaleMode)
        {
        case SM_NoScale: {
            float scaledw = Viewport.AspectRatio * width * Viewport.Scale;
            float scaledh = height * Viewport.Scale;
            switch (ViewAlignment)
            {
            case Align_Center:
                VisibleFrameRect.Left = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rw * 0.5 - scaledw * 0.5));
                VisibleFrameRect.Top = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rh * 0.5 - scaledh * 0.5));
                break;
            case Align_TopLeft:
                VisibleFrameRect.Left = 0.0f;
                VisibleFrameRect.Top = 0.0f;
                break;
            case Align_TopCenter:
                VisibleFrameRect.Left = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rw * 0.5 - scaledw * 0.5));
                VisibleFrameRect.Top = 0.0f;
                break;
            case Align_TopRight:
                VisibleFrameRect.Left = rw - scaledw;
                VisibleFrameRect.Top = 0.0f;
                break;
            case Align_BottomLeft:
                VisibleFrameRect.Left = 0.0f;
                VisibleFrameRect.Top = rh - scaledh;
                break;
            case Align_BottomCenter:
                VisibleFrameRect.Left = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rw * 0.5 - scaledw * 0.5));
                VisibleFrameRect.Top = rh - scaledh;
                break;
            case Align_BottomRight:
                VisibleFrameRect.Left = rw - scaledw;
                VisibleFrameRect.Top = rh - scaledh;
                break;
            case Align_CenterLeft:
                VisibleFrameRect.Left = 0.0f;
                VisibleFrameRect.Top = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rh * 0.5 - scaledh * 0.5));
                break;
            case Align_CenterRight:
                VisibleFrameRect.Left = rw - scaledw;
                VisibleFrameRect.Top = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rh * 0.5 - scaledh * 0.5));
                break;
            }
            VisibleFrameRect.Right = scaledw + VisibleFrameRect.Left;
            VisibleFrameRect.Bottom = VisibleFrameRect.Top + scaledh;
            ViewOffsetX = TwipsToPixels<float>(VisibleFrameRect.Left);
            ViewOffsetY = TwipsToPixels<float>(VisibleFrameRect.Top);
            ViewScaleX = Viewport.AspectRatio * Viewport.Scale;
            ViewScaleY = Viewport.Scale;
            break;
        }
        case SM_ShowAll:
        case SM_NoBorder: {
            float aw = Viewport.AspectRatio * width;
            if ((ViewScaleMode == SM_ShowAll && aw / rw < height / rh) ||
                (ViewScaleMode == SM_NoBorder && aw / rw > height / rh))
            {
                float nh = rw * height / aw;
                VisibleFrameRect.Left = 0.0f;
                VisibleFrameRect.Top = rh * 0.5 - nh * 0.5;
                VisibleFrameRect.Right = (volatile float &)VisibleFrameRect.Left + rw;
                VisibleFrameRect.Bottom = nh + (volatile float &)VisibleFrameRect.Top;
                ViewOffsetX = 0.0f;
                ViewOffsetY = TwipsToPixels<float>((volatile float &)VisibleFrameRect.Top);
                ViewScaleX = width != 0.0f ? rw / width : 0.0f;
                ViewScaleY = ViewScaleX / Viewport.AspectRatio;
            }
            else
            {
                float nw = aw * rh / height;
                VisibleFrameRect.Left = rw * 0.5 - nw * 0.5;
                VisibleFrameRect.Top = 0.0f;
                VisibleFrameRect.Right = (volatile float &)VisibleFrameRect.Left + nw;
                VisibleFrameRect.Bottom = rh + (volatile float &)VisibleFrameRect.Top;
                ViewOffsetX = TwipsToPixels<float>((volatile float &)VisibleFrameRect.Left);
                ViewOffsetY = 0.0f;
                ViewScaleY = height != 0.0f ? rh / height : 0.0f;
                ViewScaleX = ViewScaleY * Viewport.AspectRatio;
            }
            break;
        }
        case SM_ExactFit:
            VisibleFrameRect.Top = 0.0f;
            VisibleFrameRect.Left = 0.0f;
            VisibleFrameRect.Right = (volatile float &)VisibleFrameRect.Left + rw;
            VisibleFrameRect.Bottom = (volatile float &)VisibleFrameRect.Top + rh;
            ViewOffsetY = 0.0f;
            ViewOffsetX = 0.0f;
            ViewScaleX =
                width != 0.0f
                    ? (float)((volatile float &)VisibleFrameRect.Right - (volatile float &)VisibleFrameRect.Left) /
                          width
                    : 0.0f;
            ViewScaleY =
                height != 0.0f
                    ? (float)((volatile float &)VisibleFrameRect.Bottom - (volatile float &)VisibleFrameRect.Top) /
                          height
                    : 0.0f;
            break;
        }
        float isx = 1.0f / ViewScaleX, isy = 1.0f / ViewScaleY;
        PixelScale = isy < isx ? isx : isy;
    }
    else
    {
        ViewOffsetX = ViewOffsetY = 0.0f;
        ViewScaleX = ViewScaleY = 1.0f;
        PixelScale = TwipsToPixels<float>(20.0f);
    }
    ViewportMatrix = GMatrix2D::Translation(-VisibleFrameRect.Left, -VisibleFrameRect.Top);
    float xs = Viewport.Width / VisibleFrameRect.Width();
    float ys = Viewport.Height / VisibleFrameRect.Height();
    ViewportMatrix.M_[0][0] *= xs;
    ViewportMatrix.M_[0][1] *= xs;
    ViewportMatrix.M_[0][2] *= xs;
    ViewportMatrix.M_[1][0] *= ys;
    for (int col = 1; col < 3; ++col)
        ViewportMatrix.M_[1][col] *= ys;
    ViewportMatrix.AppendTranslation((float)Viewport.Left, (float)Viewport.Top);
    if (old.Left != VisibleFrameRect.Left || old.Right != VisibleFrameRect.Right || old.Top != VisibleFrameRect.Top ||
        old.Bottom != VisibleFrameRect.Bottom || oldtx != ViewOffsetX || oldty != ViewOffsetY || oldsx != ViewScaleX ||
        oldsy != ViewScaleY || oldinv != PixelScale)
        DirtyFlag = true;
}
