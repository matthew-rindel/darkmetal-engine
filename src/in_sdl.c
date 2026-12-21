#include <SDL.h>
#include "quakedef.h"
#include "input.h"


extern in_joystate_t in_joystate;

extern cvar_t joy_index;
extern cvar_t joy_enable;
extern cvar_t joy_detected;
extern cvar_t joy_active;
extern cvar_t in_mouse;
extern float in_windowmouse_x, in_windowmouse_y;
extern float in_mouse_x, in_mouse_y;

static SDL_Joystick* in_sdljoystick = NULL;

/////////////////////////
// Input handling
////
//TODO: Add error checking

#ifndef SDLK_PERCENT
#define SDLK_PERCENT '%'
#define SDLK_PRINTSCREEN SDLK_PRINT
#define SDLK_SCROLLLOCK SDLK_SCROLLOCK
#define SDLK_NUMLOCKCLEAR SDLK_NUMLOCK
#define SDLK_KP_1 SDLK_KP1
#define SDLK_KP_2 SDLK_KP2
#define SDLK_KP_3 SDLK_KP3
#define SDLK_KP_4 SDLK_KP4
#define SDLK_KP_5 SDLK_KP5
#define SDLK_KP_6 SDLK_KP6
#define SDLK_KP_7 SDLK_KP7
#define SDLK_KP_8 SDLK_KP8
#define SDLK_KP_9 SDLK_KP9
#define SDLK_KP_0 SDLK_KP0
#endif

static keynum_t buttonremap[] =
{
	K_MOUSE1,
	K_MOUSE3,
	K_MOUSE2,
	K_MOUSE4,
	K_MOUSE5,
	K_MOUSE6,
	K_MOUSE7,
	K_MOUSE8,
	K_MOUSE9,
	K_MOUSE10,
	K_MOUSE11,
	K_MOUSE12,
	K_MOUSE13,
	K_MOUSE14,
	K_MOUSE15,
	K_MOUSE16,
};

static int MapKey(unsigned int sdlkey)
{
	switch (sdlkey)
	{
	default: return 0;
		//	case SDLK_UNKNOWN:            return K_UNKNOWN;
	case SDLK_RETURN:             return K_ENTER;
	case SDLK_ESCAPE:             return K_ESCAPE;
	case SDLK_BACKSPACE:          return K_BACKSPACE;
	case SDLK_TAB:                return K_TAB;
	case SDLK_SPACE:              return K_SPACE;
	case SDLK_EXCLAIM:            return '!';
	case SDLK_QUOTEDBL:           return '"';
	case SDLK_HASH:               return '#';
	case SDLK_PERCENT:            return '%';
	case SDLK_DOLLAR:             return '$';
	case SDLK_AMPERSAND:          return '&';
	case SDLK_QUOTE:              return '\'';
	case SDLK_LEFTPAREN:          return '(';
	case SDLK_RIGHTPAREN:         return ')';
	case SDLK_ASTERISK:           return '*';
	case SDLK_PLUS:               return '+';
	case SDLK_COMMA:              return ',';
	case SDLK_MINUS:              return '-';
	case SDLK_PERIOD:             return '.';
	case SDLK_SLASH:              return '/';
	case SDLK_0:                  return '0';
	case SDLK_1:                  return '1';
	case SDLK_2:                  return '2';
	case SDLK_3:                  return '3';
	case SDLK_4:                  return '4';
	case SDLK_5:                  return '5';
	case SDLK_6:                  return '6';
	case SDLK_7:                  return '7';
	case SDLK_8:                  return '8';
	case SDLK_9:                  return '9';
	case SDLK_COLON:              return ':';
	case SDLK_SEMICOLON:          return ';';
	case SDLK_LESS:               return '<';
	case SDLK_EQUALS:             return '=';
	case SDLK_GREATER:            return '>';
	case SDLK_QUESTION:           return '?';
	case SDLK_AT:                 return '@';
	case SDLK_LEFTBRACKET:        return '[';
	case SDLK_BACKSLASH:          return '\\';
	case SDLK_RIGHTBRACKET:       return ']';
	case SDLK_CARET:              return '^';
	case SDLK_UNDERSCORE:         return '_';
	case SDLK_BACKQUOTE:          return '`';
	case SDLK_a:                  return 'a';
	case SDLK_b:                  return 'b';
	case SDLK_c:                  return 'c';
	case SDLK_d:                  return 'd';
	case SDLK_e:                  return 'e';
	case SDLK_f:                  return 'f';
	case SDLK_g:                  return 'g';
	case SDLK_h:                  return 'h';
	case SDLK_i:                  return 'i';
	case SDLK_j:                  return 'j';
	case SDLK_k:                  return 'k';
	case SDLK_l:                  return 'l';
	case SDLK_m:                  return 'm';
	case SDLK_n:                  return 'n';
	case SDLK_o:                  return 'o';
	case SDLK_p:                  return 'p';
	case SDLK_q:                  return 'q';
	case SDLK_r:                  return 'r';
	case SDLK_s:                  return 's';
	case SDLK_t:                  return 't';
	case SDLK_u:                  return 'u';
	case SDLK_v:                  return 'v';
	case SDLK_w:                  return 'w';
	case SDLK_x:                  return 'x';
	case SDLK_y:                  return 'y';
	case SDLK_z:                  return 'z';
	case SDLK_CAPSLOCK:           return K_CAPSLOCK;
	case SDLK_F1:                 return K_F1;
	case SDLK_F2:                 return K_F2;
	case SDLK_F3:                 return K_F3;
	case SDLK_F4:                 return K_F4;
	case SDLK_F5:                 return K_F5;
	case SDLK_F6:                 return K_F6;
	case SDLK_F7:                 return K_F7;
	case SDLK_F8:                 return K_F8;
	case SDLK_F9:                 return K_F9;
	case SDLK_F10:                return K_F10;
	case SDLK_F11:                return K_F11;
	case SDLK_F12:                return K_F12;
	case SDLK_PAUSE:              return K_PAUSE;
	case SDLK_INSERT:             return K_INS;
	case SDLK_HOME:               return K_HOME;
	case SDLK_PAGEUP:             return K_PGUP;
#ifdef __IPHONEOS__
	case SDLK_DELETE:             return K_BACKSPACE;
#else
	case SDLK_DELETE:             return K_DEL;
#endif
	case SDLK_END:                return K_END;
	case SDLK_PAGEDOWN:           return K_PGDN;
	case SDLK_RIGHT:              return K_RIGHTARROW;
	case SDLK_LEFT:               return K_LEFTARROW;
	case SDLK_DOWN:               return K_DOWNARROW;
	case SDLK_UP:                 return K_UPARROW;
	case SDLK_KP_DIVIDE:          return K_KP_DIVIDE;
	case SDLK_KP_MULTIPLY:        return K_KP_MULTIPLY;
	case SDLK_KP_MINUS:           return K_KP_MINUS;
	case SDLK_KP_PLUS:            return K_KP_PLUS;
	case SDLK_KP_ENTER:           return K_KP_ENTER;
	case SDLK_KP_PERIOD:          return K_KP_PERIOD;
		//	case SDLK_APPLICATION:        return K_APPLICATION;
		//	case SDLK_POWER:              return K_POWER;
	case SDLK_KP_EQUALS:          return K_KP_EQUALS;
		//	case SDLK_F13:                return K_F13;
		//	case SDLK_F14:                return K_F14;
		//	case SDLK_F15:                return K_F15;
		//	case SDLK_F16:                return K_F16;
		//	case SDLK_F17:                return K_F17;
		//	case SDLK_F18:                return K_F18;
		//	case SDLK_F19:                return K_F19;
		//	case SDLK_F20:                return K_F20;
		//	case SDLK_F21:                return K_F21;
		//	case SDLK_F22:                return K_F22;
		//	case SDLK_F23:                return K_F23;
		//	case SDLK_F24:                return K_F24;
		//	case SDLK_EXECUTE:            return K_EXECUTE;
		//	case SDLK_HELP:               return K_HELP;
		//	case SDLK_MENU:               return K_MENU;
		//	case SDLK_SELECT:             return K_SELECT;
		//	case SDLK_STOP:               return K_STOP;
		//	case SDLK_AGAIN:              return K_AGAIN;
		//	case SDLK_UNDO:               return K_UNDO;
		//	case SDLK_CUT:                return K_CUT;
		//	case SDLK_COPY:               return K_COPY;
		//	case SDLK_PASTE:              return K_PASTE;
		//	case SDLK_FIND:               return K_FIND;
		//	case SDLK_MUTE:               return K_MUTE;
		//	case SDLK_VOLUMEUP:           return K_VOLUMEUP;
		//	case SDLK_VOLUMEDOWN:         return K_VOLUMEDOWN;
		//	case SDLK_KP_COMMA:           return K_KP_COMMA;
		//	case SDLK_KP_EQUALSAS400:     return K_KP_EQUALSAS400;
		//	case SDLK_ALTERASE:           return K_ALTERASE;
		//	case SDLK_SYSREQ:             return K_SYSREQ;
		//	case SDLK_CANCEL:             return K_CANCEL;
		//	case SDLK_CLEAR:              return K_CLEAR;
		//	case SDLK_PRIOR:              return K_PRIOR;
		//	case SDLK_RETURN2:            return K_RETURN2;
		//	case SDLK_SEPARATOR:          return K_SEPARATOR;
		//	case SDLK_OUT:                return K_OUT;
		//	case SDLK_OPER:               return K_OPER;
		//	case SDLK_CLEARAGAIN:         return K_CLEARAGAIN;
		//	case SDLK_CRSEL:              return K_CRSEL;
		//	case SDLK_EXSEL:              return K_EXSEL;
		//	case SDLK_KP_00:              return K_KP_00;
		//	case SDLK_KP_000:             return K_KP_000;
		//	case SDLK_THOUSANDSSEPARATOR: return K_THOUSANDSSEPARATOR;
		//	case SDLK_DECIMALSEPARATOR:   return K_DECIMALSEPARATOR;
		//	case SDLK_CURRENCYUNIT:       return K_CURRENCYUNIT;
		//	case SDLK_CURRENCYSUBUNIT:    return K_CURRENCYSUBUNIT;
		//	case SDLK_KP_LEFTPAREN:       return K_KP_LEFTPAREN;
		//	case SDLK_KP_RIGHTPAREN:      return K_KP_RIGHTPAREN;
		//	case SDLK_KP_LEFTBRACE:       return K_KP_LEFTBRACE;
		//	case SDLK_KP_RIGHTBRACE:      return K_KP_RIGHTBRACE;
		//	case SDLK_KP_TAB:             return K_KP_TAB;
		//	case SDLK_KP_BACKSPACE:       return K_KP_BACKSPACE;
		//	case SDLK_KP_A:               return K_KP_A;
		//	case SDLK_KP_B:               return K_KP_B;
		//	case SDLK_KP_C:               return K_KP_C;
		//	case SDLK_KP_D:               return K_KP_D;
		//	case SDLK_KP_E:               return K_KP_E;
		//	case SDLK_KP_F:               return K_KP_F;
		//	case SDLK_KP_XOR:             return K_KP_XOR;
		//	case SDLK_KP_POWER:           return K_KP_POWER;
		//	case SDLK_KP_PERCENT:         return K_KP_PERCENT;
		//	case SDLK_KP_LESS:            return K_KP_LESS;
		//	case SDLK_KP_GREATER:         return K_KP_GREATER;
		//	case SDLK_KP_AMPERSAND:       return K_KP_AMPERSAND;
		//	case SDLK_KP_DBLAMPERSAND:    return K_KP_DBLAMPERSAND;
		//	case SDLK_KP_VERTICALBAR:     return K_KP_VERTICALBAR;
		//	case SDLK_KP_DBLVERTICALBAR:  return K_KP_DBLVERTICALBAR;
		//	case SDLK_KP_COLON:           return K_KP_COLON;
		//	case SDLK_KP_HASH:            return K_KP_HASH;
		//	case SDLK_KP_SPACE:           return K_KP_SPACE;
		//	case SDLK_KP_AT:              return K_KP_AT;
		//	case SDLK_KP_EXCLAM:          return K_KP_EXCLAM;
		//	case SDLK_KP_MEMSTORE:        return K_KP_MEMSTORE;
		//	case SDLK_KP_MEMRECALL:       return K_KP_MEMRECALL;
		//	case SDLK_KP_MEMCLEAR:        return K_KP_MEMCLEAR;
		//	case SDLK_KP_MEMADD:          return K_KP_MEMADD;
		//	case SDLK_KP_MEMSUBTRACT:     return K_KP_MEMSUBTRACT;
		//	case SDLK_KP_MEMMULTIPLY:     return K_KP_MEMMULTIPLY;
		//	case SDLK_KP_MEMDIVIDE:       return K_KP_MEMDIVIDE;
		//	case SDLK_KP_PLUSMINUS:       return K_KP_PLUSMINUS;
		//	case SDLK_KP_CLEAR:           return K_KP_CLEAR;
		//	case SDLK_KP_CLEARENTRY:      return K_KP_CLEARENTRY;
		//	case SDLK_KP_BINARY:          return K_KP_BINARY;
		//	case SDLK_KP_OCTAL:           return K_KP_OCTAL;
		//	case SDLK_KP_DECIMAL:         return K_KP_DECIMAL;
		//	case SDLK_KP_HEXADECIMAL:     return K_KP_HEXADECIMAL;
	case SDLK_LCTRL:              return K_CTRL;
	case SDLK_LSHIFT:             return K_SHIFT;
	case SDLK_LALT:               return K_ALT;
		//	case SDLK_LGUI:               return K_LGUI;
	case SDLK_RCTRL:              return K_CTRL;
	case SDLK_RSHIFT:             return K_SHIFT;
	case SDLK_RALT:               return K_ALT;
		//	case SDLK_RGUI:               return K_RGUI;
		//	case SDLK_MODE:               return K_MODE;
		//	case SDLK_AUDIONEXT:          return K_AUDIONEXT;
		//	case SDLK_AUDIOPREV:          return K_AUDIOPREV;
		//	case SDLK_AUDIOSTOP:          return K_AUDIOSTOP;
		//	case SDLK_AUDIOPLAY:          return K_AUDIOPLAY;
		//	case SDLK_AUDIOMUTE:          return K_AUDIOMUTE;
		//	case SDLK_MEDIASELECT:        return K_MEDIASELECT;
		//	case SDLK_WWW:                return K_WWW;
		//	case SDLK_MAIL:               return K_MAIL;
		//	case SDLK_CALCULATOR:         return K_CALCULATOR;
		//	case SDLK_COMPUTER:           return K_COMPUTER;
		//	case SDLK_AC_SEARCH:          return K_AC_SEARCH; // Android button
		//	case SDLK_AC_HOME:            return K_AC_HOME; // Android button
	case SDLK_AC_BACK:            return K_ESCAPE; // Android button
		//	case SDLK_AC_FORWARD:         return K_AC_FORWARD; // Android button
		//	case SDLK_AC_STOP:            return K_AC_STOP; // Android button
		//	case SDLK_AC_REFRESH:         return K_AC_REFRESH; // Android button
		//	case SDLK_AC_BOOKMARKS:       return K_AC_BOOKMARKS; // Android button
		//	case SDLK_BRIGHTNESSDOWN:     return K_BRIGHTNESSDOWN;
		//	case SDLK_BRIGHTNESSUP:       return K_BRIGHTNESSUP;
		//	case SDLK_DISPLAYSWITCH:      return K_DISPLAYSWITCH;
		//	case SDLK_KBDILLUMTOGGLE:     return K_KBDILLUMTOGGLE;
		//	case SDLK_KBDILLUMDOWN:       return K_KBDILLUMDOWN;
		//	case SDLK_KBDILLUMUP:         return K_KBDILLUMUP;
		//	case SDLK_EJECT:              return K_EJECT;
		//	case SDLK_SLEEP:              return K_SLEEP;
	}
}

void VID_ShowCursor(qboolean hidecursor);
void IN_SetMouse(qboolean relative, qboolean hidecursor)
{
	SDL_bool sdlRelative = relative ? SDL_TRUE : SDL_FALSE;
	if (SDL_GetRelativeMouseMode() != sdlRelative)
	{
		cl_ignoremousemoves = 2;
		SDL_SetRelativeMouseMode(sdlRelative);
	}
	VID_ShowCursor(hidecursor);
}

void IN_BuildJoyState(in_joystate_t* joystate)
{
	IN_Shared_BuildJoyState_Begin(joystate);

	if (in_sdljoystick)
	{
		SDL_Joystick* joy = in_sdljoystick;
		int j;
		int numaxes;
		int numbuttons;
		numaxes = SDL_JoystickNumAxes(joy);
		for (j = 0; j < numaxes; j++)
			joystate->axis[j] = SDL_JoystickGetAxis(joy, j) * (1.0f / 32767.0f);
		numbuttons = SDL_JoystickNumButtons(joy);
		for (j = 0; j < numbuttons; j++)
			joystate->button[j] = SDL_JoystickGetButton(joy, j);
	}

	IN_Shared_BuildJoyState_Finish(joystate);
}

void IN_Move(void)
{
	int x, y;
	in_joystate_t joystate;

	if (SDL_GetRelativeMouseMode() == SDL_TRUE)
	{
		SDL_GetRelativeMouseState(&x, &y);
		in_mouse_x = x;
		in_mouse_y = y;
	}

	SDL_GetMouseState(&x, &y);
	in_windowmouse_x = x;
	in_windowmouse_y = y;
	IN_BuildJoyState(&joystate);
	IN_ApplyJoyState(&joystate);
}

static int in_sdljoystickindex = -1;
void IN_EnableJoystick(qboolean enable)
{
	int index = joy_enable.integer > 0 ? joy_index.integer : -1;
	int numsdljoysticks;
	qboolean success = false;
	int sharedcount = 0;
	int sdlindex = -1;
	sharedcount = IN_Shared_SetJoystick(index);
	if (index >= 0 && index < sharedcount)
		success = true;
	sdlindex = index - sharedcount;

	numsdljoysticks = SDL_NumJoysticks();
	if (sdlindex < 0 || sdlindex >= numsdljoysticks)
		sdlindex = -1;

	// update cvar containing count of XInput joysticks + SDL joysticks
	if (joy_detected.integer != sharedcount + numsdljoysticks)
		Cvar_SetValueQuick(&joy_detected, sharedcount + numsdljoysticks);

	if (in_sdljoystickindex != sdlindex)
	{
		in_sdljoystickindex = sdlindex;
		// close SDL joystick if active
		if (in_sdljoystick)
			SDL_JoystickClose(in_sdljoystick);
		in_sdljoystick = NULL;
		if (sdlindex >= 0)
		{
			in_sdljoystick = SDL_JoystickOpen(sdlindex);
			if (in_sdljoystick)
			{
				const char* joystickname = SDL_JoystickName(in_sdljoystick);
				Con_Printf("Joystick %i opened (SDL_Joystick %i is \"%s\" with %i axes, %i buttons, %i balls)\n", index, sdlindex, joystickname, (int)SDL_JoystickNumAxes(in_sdljoystick), (int)SDL_JoystickNumButtons(in_sdljoystick), (int)SDL_JoystickNumBalls(in_sdljoystick));
			}
			else
			{
				Con_Printf("Joystick %i failed (SDL_JoystickOpen(%i) returned: %s)\n", index, sdlindex, SDL_GetError());
				sdlindex = -1;
			}
		}
	}

	if (sdlindex >= 0)
		success = true;

	if (joy_active.integer != (success ? 1 : 0))
		Cvar_SetValueQuick(&joy_active, success ? 1 : 0);
}

void Sys_SendKeyEvents(void)
{
	int keycode;
	int i;
	int j;
	int unicode;
	SDL_Event event;

	IN_EnableJoystick(true);

	while (SDL_PollEvent(&event))
		switch (event.type) {
		case SDL_QUIT:
			Sys_Quit(0);
			break;
		case SDL_KEYDOWN:
		case SDL_KEYUP:
			keycode = MapKey(event.key.keysym.sym);
			if (!IN_JoyBlockEmulatedKeys(keycode))
				Key_Event(keycode, 0, (event.key.state == SDL_PRESSED));
			break;
		case SDL_MOUSEBUTTONDOWN:
		case SDL_MOUSEBUTTONUP:
			if (event.button.button > 0 && event.button.button <= ARRAY_SIZE(buttonremap))
				Key_Event(buttonremap[event.button.button - 1], 0, event.button.state == SDL_PRESSED);
			break;
		case SDL_MOUSEWHEEL:
			// TODO support wheel x direction.
			i = event.wheel.y;
			while (i > 0) {
				--i;
				Key_Event(K_MWHEELUP, 0, true);
				Key_Event(K_MWHEELUP, 0, false);
			}
			while (i < 0) {
				++i;
				Key_Event(K_MWHEELDOWN, 0, true);
				Key_Event(K_MWHEELDOWN, 0, false);
			}
			break;
		case SDL_JOYBUTTONDOWN:
		case SDL_JOYBUTTONUP:
		case SDL_JOYAXISMOTION:
		case SDL_JOYBALLMOTION:
		case SDL_JOYHATMOTION:
			break;
		case SDL_TEXTEDITING:
			// FIXME!  this is where composition gets supported
			break;
		case SDL_TEXTINPUT:
			// we have some characters to parse
		{
			unicode = 0;
			for (i = 0; event.text.text[i];)
			{
				unicode = event.text.text[i++];
				if (unicode & 0x80)
				{
					// UTF-8 character
					// strip high bits (we could count these to validate character length but we don't)
					for (j = 0x80; unicode & j; j >>= 1)
						unicode ^= j;
					for (; (event.text.text[i] & 0xC0) == 0x80; i++)
						unicode = (unicode << 6) | (event.text.text[i] & 0x3F);
					// low characters are invalid and could be bad, so replace them
					if (unicode < 0x80)
						unicode = '?'; // we could use 0xFFFD instead, the unicode substitute character
				}
				//Con_DPrintf("SDL_TEXTINPUT: K_TEXT %i \n", unicode);

				Key_Event(K_TEXT, unicode, true);
				Key_Event(K_TEXT, unicode, false);
			}
		}
		break;
		case SDL_MOUSEMOTION:
			break;
		default:
			break;
		}
}


void IN_Shared_Init();

void IN_Init()
{
	IN_Shared_Init();
	qboolean in_sdl_initjoysticksystem = false;
	in_sdl_initjoysticksystem = SDL_InitSubSystem(SDL_INIT_JOYSTICK) >= 0;
	if (!in_sdl_initjoysticksystem)
		Con_Printf("Failed to init SDL joystick subsystem: %s\n", SDL_GetError());

}

void IN_Shutdown()
{
	IN_EnableJoystick(false);
	IN_SetMouse(false, false);
	SDL_QuitSubSystem(SDL_INIT_JOYSTICK);
}