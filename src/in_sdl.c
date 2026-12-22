#include <SDL.h>
#include "quakedef.h"
#include "input.h"

extern in_joystate_t in_joystate;

typedef struct sdl_joystate_t
{
	in_joystate_t state;
	SDL_JoystickID instance_id;
	qboolean is_active;
} sdl_joystate_t;

sdl_joystate_t* FindFreeState();
sdl_joystate_t* FindBoundState(SDL_JoystickID);
void ClearBoundState(SDL_JoystickID);
sdl_joystate_t* FindActiveState();
void ActivateBoundDevice(SDL_JoystickID id);

static sdl_joystate_t pending_joystate[16];

extern cvar_t joy_index;
extern cvar_t joy_enable;
extern cvar_t joy_detected;
extern cvar_t joy_active;
extern cvar_t in_mouse;
extern float in_windowmouse_x, in_windowmouse_y;
extern float in_mouse_x, in_mouse_y;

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
	case SDLK_KP_EQUALS:          return K_KP_EQUALS;
	case SDLK_LCTRL:              return K_CTRL;
	case SDLK_LSHIFT:             return K_SHIFT;
	case SDLK_LALT:               return K_ALT;
	case SDLK_RCTRL:              return K_CTRL;
	case SDLK_RSHIFT:             return K_SHIFT;
	case SDLK_RALT:               return K_ALT;
	case SDLK_AC_BACK:            return K_ESCAPE; // Android button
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

void IN_Move(void)
{
	int x, y;
	
	if (SDL_GetRelativeMouseMode() == SDL_TRUE)
	{
		SDL_GetRelativeMouseState(&x, &y);
		in_mouse_x = x;
		in_mouse_y = y;
	}

	SDL_GetMouseState(&x, &y);
	in_windowmouse_x = x;
	in_windowmouse_y = y;

	if (!joy_enable.integer)
	{
		in_joystate_t temp = { 0 };
		IN_ApplyJoyState(&temp);
		return;
	}

	sdl_joystate_t* active = FindActiveState();

	if (active)
	{
		IN_ApplyJoyState(&active->state);
	}
}

int ControllerButtonMapping[] = {
	SDL_CONTROLLER_BUTTON_DPAD_UP,
	SDL_CONTROLLER_BUTTON_DPAD_DOWN,
	SDL_CONTROLLER_BUTTON_DPAD_LEFT,
	SDL_CONTROLLER_BUTTON_DPAD_RIGHT,
	SDL_CONTROLLER_BUTTON_START,
	SDL_CONTROLLER_BUTTON_BACK,
	SDL_CONTROLLER_BUTTON_LEFTSTICK,
	SDL_CONTROLLER_BUTTON_RIGHTSTICK,
	SDL_CONTROLLER_BUTTON_LEFTSHOULDER,
	SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,
	SDL_CONTROLLER_BUTTON_A,
	SDL_CONTROLLER_BUTTON_B,
	SDL_CONTROLLER_BUTTON_X,
	SDL_CONTROLLER_BUTTON_Y
};

int ControllerAxisMapping[] = {
	SDL_CONTROLLER_AXIS_LEFTX,
	SDL_CONTROLLER_AXIS_LEFTY,
	SDL_CONTROLLER_AXIS_RIGHTX,
	SDL_CONTROLLER_AXIS_RIGHTY,
	SDL_CONTROLLER_AXIS_TRIGGERLEFT,
	SDL_CONTROLLER_AXIS_TRIGGERRIGHT,
};

int GetButtonIndexForValue(int);
int GetAxisIndexForValue(int);

void Sys_SendKeyEvents(void)
{
	int keycode;
	int i;
	int j;
	int unicode;
	SDL_Event event;

	Cvar_SetValueQuick(&joy_detected, SDL_NumJoysticks());
	Cvar_SetValueQuick(&joy_active, joy_enable.integer && SDL_NumJoysticks() > 0 ? 1 : 0);

	while (SDL_PollEvent(&event))
		switch (event.type) {
		case SDL_QUIT:
			Sys_Quit(0);
			break;
		case SDL_KEYDOWN:
		case SDL_KEYUP:
			keycode = MapKey(event.key.keysym.sym);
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
		case SDL_TEXTINPUT:	// we have some characters to parse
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
			break;
		}
		case SDL_CONTROLLERDEVICEADDED:
		{
			sdl_joystate_t* state = FindFreeState();
			if (!state)
			{
				break;
			}

			if (!SDL_GameControllerOpen(event.cdevice.which))
			{
				break;
			}
			state->instance_id = SDL_JoystickGetDeviceInstanceID(event.cdevice.which);
			memset(&state->state, 0, sizeof(state->state));
			state->state.isController = true;
			break;
		}
		case SDL_CONTROLLERDEVICEREMOVED:
		{
			sdl_joystate_t* state = FindBoundState(event.cdevice.which);
			
			if (!state || !state->state.isController)
			{
				break;
			}
			
			if (state->is_active)
			{
				in_joystate_t temp = { 0 };
				temp.isController = true;
				IN_ApplyJoyState(&temp);
			}

			ClearBoundState(event.cdevice.which);
			SDL_GameController* pad = SDL_GameControllerFromInstanceID(event.cdevice.which);
			if (pad)
			{
				SDL_GameControllerClose(pad);
			}

			break;
		}
		case SDL_CONTROLLERBUTTONDOWN:
		{
			sdl_joystate_t* state = FindBoundState(event.cbutton.which);
			int index = GetButtonIndexForValue(event.cbutton.button);

			if (index >= 0 && state)
			{
				state->state.button[index] = 1;
				ActivateBoundDevice(event.cbutton.which);
			}

			break;
		}
		case SDL_CONTROLLERBUTTONUP:
		{
			sdl_joystate_t* state = FindBoundState(event.cbutton.which);
			int index = GetButtonIndexForValue(event.cbutton.button);

			if (index >= 0 && state)
			{
				state->state.button[index] = 0;
			}
			break;
		}
		case SDL_CONTROLLERAXISMOTION:
		{
			sdl_joystate_t* state = FindBoundState(event.caxis.which);
			int index = GetAxisIndexForValue(event.caxis.axis);
			if (index >= 0 && state)
			{
				state->state.axis[index] = event.caxis.value * (1.0f / 32767.0f);

				if (event.caxis.axis == SDL_CONTROLLER_AXIS_LEFTY || event.caxis.axis == SDL_CONTROLLER_AXIS_RIGHTY)
				{
					state->state.axis[index] *= -1.0;
				}

				// special case for axes only if there was never an
				// active item
				if ((event.caxis.axis == SDL_CONTROLLER_AXIS_LEFTY ||
					event.caxis.axis == SDL_CONTROLLER_AXIS_RIGHTY) &&
					(state->state.axis[index] >= 0.75 || state->state.axis[index] <= -0.75) &&
					!FindActiveState())
				{
					ActivateBoundDevice(event.caxis.which);
				}
				else if ((event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT || 
					event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT) &&
					state->state.axis[index] >= 0.5)
				{
					ActivateBoundDevice(event.caxis.which);
				}
			}
			break;
		}
		case SDL_JOYDEVICEADDED:
		{
			if (SDL_IsGameController(event.jdevice.which))
			{
				break;
			}
			sdl_joystate_t* state = FindFreeState();
			if (!state)
			{
				break;
			}

			if (!SDL_JoystickOpen(event.jdevice.which))
			{
				break;
			}

			state->instance_id = SDL_JoystickGetDeviceInstanceID(event.jdevice.which);
			memset(&state->state, 0, sizeof(state->state));
			state->state.isController = false;
			break;
		}
		case SDL_JOYDEVICEREMOVED:
		{
			sdl_joystate_t* state = FindBoundState(event.jdevice.which);
			if (!state || state->state.isController)
			{
				break;
			}

			if (state && state->is_active)
			{
				in_joystate_t temp = { 0 };
				IN_ApplyJoyState(&temp);
			}

			ClearBoundState(event.jdevice.which);
			SDL_Joystick* joy = SDL_JoystickFromInstanceID(event.jdevice.which);
			if (joy)
			{
				SDL_JoystickClose(joy);
			}

			break;
		}
		case SDL_JOYBUTTONDOWN:
		{
			sdl_joystate_t* state = FindBoundState(event.jbutton.which);
			if (!state || state->state.isController)
			{
				break;
			}

			int index = event.jbutton.button;
			
			if (index >= MAXJOYBUTTON - 4)
			{
				break;
			}
			
			state->state.button[index] = 1;
			ActivateBoundDevice(event.jbutton.which);
			break;
		}
		case SDL_JOYBUTTONUP:
		{
			sdl_joystate_t* state = FindBoundState(event.jbutton.which);
			if (!state || state->state.isController)
			{
				break;
			}
			int index = event.jbutton.button;
			
			if (index >= MAXJOYBUTTON - 4)
			{
				break;
			}
			
			state->state.button[index] = 0;
			break;
		}
		case SDL_JOYAXISMOTION:
		{
			sdl_joystate_t* state = FindBoundState(event.jaxis.which);
			if (!state || state->state.isController)
			{
				break;
			}

			int index = event.jaxis.axis;
			
			if (index >= MAXJOYAXIS)
			{
				break;
			}

			state->state.axis[index] = event.jaxis.value * (1.0f / 32767.0f);
			break;
		}
		case SDL_JOYHATMOTION:
		{
			sdl_joystate_t* state = FindBoundState(event.jhat.which);
			if (!state || state->state.isController)
			{
				break;
			}

			if (event.jhat.hat != 0)
			{
				break;
			}

			state->state.button[32] = (event.jhat.value & SDL_HAT_UP) != 0;
			state->state.button[33] = (event.jhat.value & SDL_HAT_DOWN) != 0;
			state->state.button[34] = (event.jhat.value & SDL_HAT_RIGHT) != 0;
			state->state.button[35] = (event.jhat.value & SDL_HAT_LEFT) != 0;
			
			if (event.jhat.value != SDL_HAT_CENTERED)
			{
				ActivateBoundDevice(event.jhat.which);
			}

			break;
		}
		default:
			break;
		}
}


void IN_Shared_Init();

void IN_Init()
{
	IN_Shared_Init();
	for (int i = 0; i < sizeof(pending_joystate) / sizeof(pending_joystate[0]); ++i)
	{
		pending_joystate[i].is_active = false;
		pending_joystate[i].instance_id = -1;
	}

	qboolean in_sdl_initjoysticksystem = false;
	in_sdl_initjoysticksystem = SDL_InitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) >= 0;
	if (!in_sdl_initjoysticksystem)
		Con_Printf("Failed to init SDL joystick subsystem: %s\n", SDL_GetError());

}

void IN_Shutdown()
{
	IN_SetMouse(false, false);
	SDL_QuitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER);
}


int GetButtonIndexForValue(int value)
{
	for (int i = 0; i < sizeof(ControllerButtonMapping) / sizeof(ControllerButtonMapping[0]); ++i)
	{
		if (ControllerButtonMapping[i] == value)
		{
			return i;
		}
	}
	return -1;
}

int GetAxisIndexForValue(int value)
{
	for (int i = 0; i < sizeof(ControllerAxisMapping) / sizeof(ControllerAxisMapping[0]); ++i)
	{
		if (ControllerAxisMapping[i] == value)
		{
			return i;
		}
	}
	return -1;
}

sdl_joystate_t* FindFreeState()
{
	return FindBoundState(-1);
}

sdl_joystate_t* FindBoundState(SDL_JoystickID id)
{
	for (int i = 0; i < sizeof(pending_joystate) / sizeof(pending_joystate[0]); ++i)
	{
		if (pending_joystate[i].instance_id == id)
		{
			return &pending_joystate[i];
		}
	}
	return NULL;
}

void ClearBoundState(SDL_JoystickID id)
{
	sdl_joystate_t* state = FindBoundState(id);

	if (!state)
	{
		return;
	}

	memset(state, 0, sizeof(*state));
	state->instance_id = -1;
}

sdl_joystate_t* FindActiveState()
{
	for (int i = 0; i < sizeof(pending_joystate) / sizeof(pending_joystate[0]); ++i)
	{
		if (pending_joystate[i].is_active && pending_joystate[i].instance_id != -1)
		{
			return &pending_joystate[i];
		}
	}

	return NULL;
}

void ActivateBoundDevice(SDL_JoystickID id)
{
	for (int i = 0; i < sizeof(pending_joystate) / sizeof(pending_joystate[0]); ++i)
	{
		pending_joystate[i].is_active = pending_joystate[i].instance_id == id;
	}
}