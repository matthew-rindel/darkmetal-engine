/*
Copyright (C) 1996-1997 Id Software, Inc.

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/
/// \file input.h -- external (non-keyboard) input devices

#ifndef INPUT_H
#define INPUT_H

extern cvar_t in_pitch_min;
extern cvar_t in_pitch_max;

extern qboolean in_client_mouse;

//enum input_dest_e {input_game,input_message,input_menu} input_dest;

void IN_Move (void);
// add additional movement on top of the keyboard move cmd

#define IN_BESTWEAPON_MAX 32
typedef struct
{
	char name[32];
	int impulse;
	int activeweaponcode;
	int weaponbit;
	int ammostat;
	int ammomin;
	/// \TODO add a parameter for the picture to be used by the sbar, and use it there
}
in_bestweapon_info_t;
extern in_bestweapon_info_t in_bestweapon_info[IN_BESTWEAPON_MAX];
void IN_BestWeapon_ResetData(void); ///< call before each map so QC can start from a clean state

#define MAXJOYAXIS 16
// if this is changed, the corresponding code in vid_shared.c must be updated
#define MAXJOYBUTTON 36
typedef struct in_joystate_s
{
	float axis[MAXJOYAXIS]; // -1 to +1
	unsigned char button[MAXJOYBUTTON]; // 0 or 1
	qboolean is360; // indicates this joystick is a Microsoft Xbox 360 Controller For Windows
}
in_joystate_t;

float IN_Joystate_GetAxis(const in_joystate_t* joystate, int axis, float sensitivity, float deadzone);
void IN_ApplyJoyState(in_joystate_t* joystate);
void IN_BuildJoyState(in_joystate_t* joystate);
void IN_Shared_BuildJoyState_Begin(in_joystate_t* joystate);
void IN_Shared_BuildJoyState_Finish(in_joystate_t* joystate);
int IN_Shared_SetJoystick(int index);
qboolean IN_JoyBlockEmulatedKeys(int keycode);
void IN_EnableJoystick(qboolean enable);
void IN_SetMouse(qboolean relative, qboolean hidecursor);
void IN_Init();
void IN_Shutdown();

#endif

