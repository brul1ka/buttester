#include <citro2d.h>
#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
	u32 key;
	const char *path;
	C2D_SpriteSheet ss;
} ButtonMap;

int main(int argc, char **argv)
{
	gfxInitDefault();
	romfsInit();
	C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();

	C3D_RenderTarget *top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
	C3D_RenderTarget *bottom = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);

	C2D_SpriteSheet console = C2D_SpriteSheetLoad("romfs:/gfx/CONSOLE.t3x");
	C2D_SpriteSheet cstick = C2D_SpriteSheetLoad("romfs:/gfx/CSTICK.t3x");
	C2D_SpriteSheet cpad = C2D_SpriteSheetLoad("romfs:/gfx/CPAD.t3x");
	C2D_SpriteSheet bottomBg = C2D_SpriteSheetLoad("romfs:/gfx/BOTTOM.t3x");

	ButtonMap buttons[] = {
		{KEY_A, "romfs:/gfx/00_KEY_A.t3x", NULL},
		{KEY_B, "romfs:/gfx/01_KEY_B.t3x", NULL},
		{KEY_X, "romfs:/gfx/10_KEY_X.t3x", NULL},
		{KEY_Y, "romfs:/gfx/11_KEY_Y.t3x", NULL},
		{KEY_START, "romfs:/gfx/03_KEY_START.t3x", NULL},
		{KEY_SELECT, "romfs:/gfx/02_KEY_SELECT.t3x", NULL},
		{KEY_DRIGHT, "romfs:/gfx/04_KEY_DRIGHT.t3x", NULL},
		{KEY_DLEFT, "romfs:/gfx/05_KEY_DLEFT.t3x", NULL},
		{KEY_DUP, "romfs:/gfx/06_KEY_DUP.t3x", NULL},
		{KEY_DDOWN, "romfs:/gfx/07_KEY_DDOWN.t3x", NULL},
		{KEY_R, "romfs:/gfx/08_KEY_R.t3x", NULL},
		{KEY_L, "romfs:/gfx/09_KEY_L.t3x", NULL},
		{KEY_ZL, "romfs:/gfx/14_KEY_ZL.t3x", NULL},
		{KEY_ZR, "romfs:/gfx/15_KEY_ZR.t3x", NULL},
	};

	const int numButtons = sizeof(buttons) / sizeof(buttons[0]);

	for (int i = 0; i < numButtons; i++)
	{
		buttons[i].ss = C2D_SpriteSheetLoad(buttons[i].path);
	}

	C2D_Image consoleImg = C2D_SpriteSheetGetImage(console, 0);
	C2D_Image cstickImg = C2D_SpriteSheetGetImage(cstick, 0);
	C2D_Image cpadImg = C2D_SpriteSheetGetImage(cpad, 0);
	C2D_Image bottomBgImg = C2D_SpriteSheetGetImage(bottomBg, 0);

	C2D_TextBuf staticBuf = C2D_TextBufNew(1024);
	C2D_Text textObj;

	while (aptMainLoop())
	{
		hidScanInput();

		circlePosition posCircle;
		circlePosition posCstick;
		touchPosition posTouch;
		hidCircleRead(&posCircle);
		hidCstickRead(&posCstick);
		hidTouchRead(&posTouch);

		u32 kHeld = hidKeysHeld();
		if (kHeld & KEY_START)
			break;

		C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

		// --- TOP ---
		C2D_TargetClear(top, C2D_Color32(30, 30, 30, 255));
		C2D_SceneBegin(top);

		C2D_DrawImageAt(consoleImg, 0, 0, 0.0f, NULL, 1.0f, 1.0f);

		float offX = posCircle.dx / 15.0f;
		float offY = -posCircle.dy / 15.0f;
		C2D_DrawImageAt(cpadImg, offX, offY, 1.0f, NULL, 1.0f, 1.0f);

		float cx = posCstick.dx / 20.0f;
		float cy = -posCstick.dy / 20.0f;
		C2D_DrawImageAt(cstickImg, cx, cy, 1.0f, NULL, 1.0f, 1.0f);

		for (int i = 0; i < numButtons; i++)
		{
			if (kHeld & buttons[i].key)
			{
				if (buttons[i].ss)
					C2D_DrawImageAt(C2D_SpriteSheetGetImage(buttons[i].ss, 0), 0, 0, 1.0f, NULL, 1.0f, 1.0f);
			}
		}

		// --- BOTTOM ---
		C2D_TargetClear(bottom, C2D_Color32(0, 0, 0, 255));
		C2D_SceneBegin(bottom);

		C2D_DrawImageAt(bottomBgImg, 0, 0, 0.1f, NULL, 1.0f, 1.0f);

		if (kHeld & KEY_TOUCH)
		{
			C2D_DrawRectSolid(0, posTouch.py, 0.5f, 320, 1, C2D_Color32(255, 0, 0, 150));
			C2D_DrawRectSolid(posTouch.px, 0, 0.5f, 1, 240, C2D_Color32(255, 0, 0, 150));
			C2D_DrawCircleSolid(posTouch.px, posTouch.py, 0.6f, 5.0f, C2D_Color32(255, 255, 255, 255));
		}

		C2D_TextBufClear(staticBuf);
		char buf[128];
		float tX = 10.0f;
		float tY = 10.0f;

		for (int line = 0; line < 3; line++)
		{
			if (line == 0)
				snprintf(buf, sizeof(buf), "Circle Pad: X=%04d Y=%04d", posCircle.dx, posCircle.dy);
			if (line == 1)
				snprintf(buf, sizeof(buf), "C-Stick:    X=%04d Y=%04d", posCstick.dx, posCstick.dy);
			if (line == 2)
				snprintf(buf, sizeof(buf), "Touch:      X=%03d Y=%03d", posTouch.px, posTouch.py);

			C2D_TextParse(&textObj, staticBuf, buf);
			float currentY = tY + (line * 20.0f);

			u32 black = C2D_Color32(0, 0, 0, 255);
			C2D_DrawText(&textObj, C2D_WithColor, tX - 1, currentY, 0.9f, 0.6f, 0.6f, black);
			C2D_DrawText(&textObj, C2D_WithColor, tX + 1, currentY, 0.9f, 0.6f, 0.6f, black);
			C2D_DrawText(&textObj, C2D_WithColor, tX, currentY - 1, 0.9f, 0.6f, 0.6f, black);
			C2D_DrawText(&textObj, C2D_WithColor, tX, currentY + 1, 0.9f, 0.6f, 0.6f, black);

			C2D_DrawText(&textObj, C2D_WithColor, tX, currentY, 1.0f, 0.6f, 0.6f, C2D_Color32(255, 255, 255, 255));
		}

		C3D_FrameEnd(0);
	}

	C2D_TextBufDelete(staticBuf);
	C2D_SpriteSheetFree(console);
	C2D_SpriteSheetFree(cstick);
	C2D_SpriteSheetFree(cpad);
	C2D_SpriteSheetFree(bottomBg);

	for (int i = 0; i < numButtons; i++)
	{
		if (buttons[i].ss)
			C2D_SpriteSheetFree(buttons[i].ss);
	}

	C2D_Fini();
	C3D_Fini();
	romfsExit();
	gfxExit();
	return 0;
}