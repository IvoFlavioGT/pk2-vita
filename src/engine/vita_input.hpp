//#########################
//Pekka Kana 2 - PS Vita input bridge
//Maps the Vita pad to SDL key events and the touchscreen / analog stick to
//the mouse pointer the game uses for its menus.
//#########################
#pragma once

namespace VitaInput {

// Opens the pad and touchscreen sampling.
void Init();

// Reads the pad and touchscreen and posts SDL key / mouse button events.
void Poll();

// True while a virtual key is held (the game checks key state, not events).
bool KeyHeld(int scancode);

// True while the virtual left mouse button is held.
bool MouseHeld(int button);

// Pointer move from the left analog stick, in screen buffer pixels.
void GetStick(float* dx, float* dy);

// Front touch position in 960x544 screen pixels. False when not touching.
bool GetTouch(int* x, int* y);

}
