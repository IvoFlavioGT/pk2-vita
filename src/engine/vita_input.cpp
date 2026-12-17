//#########################
//Pekka Kana 2 - PS Vita input bridge
//#########################
#include "vita_input.hpp"

#include "PLog.hpp"

#include <SDL.h>

#include <psp2/ctrl.h>
#include <psp2/touch.h>

#include <cmath>
#include <cstring>

namespace VitaInput {

namespace {

struct Binding {
    SDL_Scancode scancode;
    unsigned int mask;
};

// Pad buttons sent as keyboard keys the game already knows:
// D-pad = move, Cross = attack / confirm, Circle = back / pause,
// Square = second attack, Triangle = open gift / confirm,
// L = walk slow, R = cycle gifts, Select = toggle HUD, Start = pause.
const Binding kBindings[] = {
    { SDL_SCANCODE_UP, SCE_CTRL_UP },
    { SDL_SCANCODE_DOWN, SCE_CTRL_DOWN },
    { SDL_SCANCODE_LEFT, SCE_CTRL_LEFT },
    { SDL_SCANCODE_RIGHT, SCE_CTRL_RIGHT },
    { SDL_SCANCODE_LCTRL, SCE_CTRL_CROSS },
    { SDL_SCANCODE_RETURN, SCE_CTRL_CROSS },
    { SDL_SCANCODE_ESCAPE, SCE_CTRL_CIRCLE },
    { SDL_SCANCODE_ESCAPE, SCE_CTRL_START },
    { SDL_SCANCODE_LSHIFT, SCE_CTRL_SQUARE },
    { SDL_SCANCODE_SPACE, SCE_CTRL_TRIANGLE },
    { SDL_SCANCODE_LALT, SCE_CTRL_LTRIGGER },
    { SDL_SCANCODE_TAB, SCE_CTRL_RTRIGGER },
    { SDL_SCANCODE_F1, SCE_CTRL_SELECT },
};

bool sKeyState[SDL_NUM_SCANCODES];
unsigned int sPrevButtons;
bool sMouseHeld;
bool sTouchActive;
int sTouchX;
int sTouchY;
int sStickDx;
int sStickDy;

void PushKey(SDL_Scancode scancode, bool down)
{
    SDL_Event event;
    std::memset(&event, 0, sizeof(event));
    event.type = down ? SDL_KEYDOWN : SDL_KEYUP;
    event.key.type = event.type;
    event.key.timestamp = SDL_GetTicks();
    event.key.state = down ? SDL_PRESSED : SDL_RELEASED;
    event.key.repeat = 0;
    event.key.keysym.scancode = scancode;
    event.key.keysym.sym = SDL_GetKeyFromScancode(scancode);
    event.key.keysym.mod = KMOD_NONE;
    SDL_PushEvent(&event);
}

void PushMouseButton(bool down, int x, int y)
{
    SDL_Event event;
    std::memset(&event, 0, sizeof(event));
    event.type = down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
    event.button.type = event.type;
    event.button.timestamp = SDL_GetTicks();
    event.button.windowID = 0;
    event.button.which = 0;
    event.button.button = SDL_BUTTON_LEFT;
    event.button.state = down ? SDL_PRESSED : SDL_RELEASED;
    event.button.clicks = 1;
    event.button.x = x;
    event.button.y = y;
    SDL_PushEvent(&event);
}

} // namespace

void Init()
{
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT, SCE_TOUCH_SAMPLING_STATE_START);
    std::memset(sKeyState, 0, sizeof(sKeyState));
    sPrevButtons = 0;
    sMouseHeld = false;
    sTouchActive = false;
    sTouchX = 0;
    sTouchY = 0;
    sStickDx = 0;
    sStickDy = 0;
}

void Poll()
{
    SceCtrlData pad;
    std::memset(&pad, 0, sizeof(pad));
    sceCtrlPeekBufferPositive(0, &pad, 1);

    const unsigned int buttons = pad.buttons;

    // Release keys that are no longer held, then press new ones.
    for (const Binding& b : kBindings) {
        bool now = false;
        for (const Binding& other : kBindings) {
            if (other.scancode == b.scancode && (buttons & other.mask) != 0)
                now = true;
        }
        if (now != sKeyState[b.scancode]) {
            sKeyState[b.scancode] = now;
            PushKey(b.scancode, now);
        }
    }
    sPrevButtons = buttons;

    // Left analog stick moves the mouse pointer (menus use it).
    sStickDx = 0;
    sStickDy = 0;
    const int ax = (int)pad.lx - 128;
    const int ay = (int)pad.ly - 128;
    if (ax > 24 || ax < -24)
        sStickDx = (int)(ax * 10.0f / 127.0f);
    if (ay > 24 || ay < -24)
        sStickDy = (int)(ay * 10.0f / 127.0f);

    // Front touchscreen: tap = left click, drag = pointer move.
    SceTouchData touch;
    std::memset(&touch, 0, sizeof(touch));
    sceTouchPeek(SCE_TOUCH_PORT_FRONT, &touch, 1);

    const bool active = touch.reportNum > 0;
    int tx = sTouchX;
    int ty = sTouchY;
    if (active) {
        tx = touch.report[0].x / 2; // 1920x1088 panel -> 960x544 screen
        ty = touch.report[0].y / 2;
        sTouchX = tx;
        sTouchY = ty;
    }

    if (active != sTouchActive) {
        sTouchActive = active;
        PushMouseButton(active, tx, ty);
    }
    if (active != sMouseHeld) {
        sMouseHeld = active;
        PLog::Write(PLog::DEBUG, "VitaInput", "touch %s at %d,%d",
            active ? "down" : "up", tx, ty);
    }
}

bool KeyHeld(int scancode)
{
    if (scancode < 0 || scancode >= SDL_NUM_SCANCODES)
        return false;
    return sKeyState[scancode];
}

bool MouseHeld(int button)
{
    return button == SDL_BUTTON_LEFT && sMouseHeld;
}

void GetStick(float* dx, float* dy)
{
    *dx = (float)sStickDx;
    *dy = (float)sStickDy;
}

bool GetTouch(int* x, int* y)
{
    if (!sTouchActive)
        return false;
    *x = sTouchX;
    *y = sTouchY;
    return true;
}

} // namespace VitaInput
