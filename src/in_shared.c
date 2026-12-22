#include "quakedef.h"
#include "input.h"

in_joystate_t in_joystate;

qboolean in_client_mouse = true;

float in_mouse_x, in_mouse_y;
float in_windowmouse_x, in_windowmouse_y;

cvar_t joy_active = { CVAR_READONLY, "joy_active", "0", "indicates that a joystick is active (detected and enabled)" };
cvar_t joy_detected = { CVAR_READONLY, "joy_detected", "0", "number of joysticks detected by engine" };
cvar_t joy_enable = { CVAR_SAVE, "joy_enable", "0", "enables joystick support" };
cvar_t joy_index = { 0, "joy_index", "0", "selects which joystick to use if you have multiple (0 uses the first controller, 1 uses the second, ...)" };
cvar_t joy_axisforward = { 0, "joy_axisforward", "1", "which joystick axis to query for forward/backward movement" };
cvar_t joy_axisside = { 0, "joy_axisside", "0", "which joystick axis to query for right/left movement" };
cvar_t joy_axisup = { 0, "joy_axisup", "-1", "which joystick axis to query for up/down movement" };
cvar_t joy_axispitch = { 0, "joy_axispitch", "3", "which joystick axis to query for looking up/down" };
cvar_t joy_axisyaw = { 0, "joy_axisyaw", "2", "which joystick axis to query for looking right/left" };
cvar_t joy_deadzoneforward = { 0, "joy_deadzoneforward", "0", "deadzone tolerance, suggested values are in the range 0 to 0.01" };
cvar_t joy_deadzoneside = { 0, "joy_deadzoneside", "0", "deadzone tolerance, suggested values are in the range 0 to 0.01" };
cvar_t joy_deadzoneup = { 0, "joy_deadzoneup", "0", "deadzone tolerance, suggested values are in the range 0 to 0.01" };
cvar_t joy_deadzonepitch = { 0, "joy_deadzonepitch", "0", "deadzone tolerance, suggested values are in the range 0 to 0.01" };
cvar_t joy_deadzoneyaw = { 0, "joy_deadzoneyaw", "0", "deadzone tolerance, suggested values are in the range 0 to 0.01" };
cvar_t joy_sensitivityforward = { 0, "joy_sensitivityforward", "-1", "movement multiplier" };
cvar_t joy_sensitivityside = { 0, "joy_sensitivityside", "1", "movement multiplier" };
cvar_t joy_sensitivityup = { 0, "joy_sensitivityup", "1", "movement multiplier" };
cvar_t joy_sensitivitypitch = { 0, "joy_sensitivitypitch", "1", "movement multiplier" };
cvar_t joy_sensitivityyaw = { 0, "joy_sensitivityyaw", "-1", "movement multiplier" };
cvar_t controller_axisforward = { 0, "controller_axisforward", "1", "which joystick axis to query for forward/backward movement" };
cvar_t controller_axisside = { 0, "controller_axisside", "0", "which joystick axis to query for right/left movement" };
cvar_t controller_axisup = { 0, "controller_axisup", "-1", "which joystick axis to query for up/down movement" };
cvar_t controller_axispitch = { 0, "controller_axispitch", "3", "which joystick axis to query for looking up/down" };
cvar_t controller_axisyaw = { 0, "controller_axisyaw", "2", "which joystick axis to query for looking right/left" };
cvar_t controller_deadzoneforward = { 0, "controller_deadzoneforward", "0.266", "deadzone tolerance, suggested values are in the range 0 to 0.01" };
cvar_t controller_deadzoneside = { 0, "controller_deadzoneside", "0.266", "deadzone tolerance, suggested values are in the range 0 to 0.01" };
cvar_t controller_deadzoneup = { 0, "controller_deadzoneup", "0.266", "deadzone tolerance, suggested values are in the range 0 to 0.01" };
cvar_t controller_deadzonepitch = { 0, "controller_deadzonepitch", "0.266", "deadzone tolerance, suggested values are in the range 0 to 0.01" };
cvar_t controller_deadzoneyaw = { 0, "controller_deadzoneyaw", "0.266", "deadzone tolerance, suggested values are in the range 0 to 0.01" };
cvar_t controller_sensitivityforward = { 0, "controller_sensitivityforward", "1", "movement multiplier" };
cvar_t controller_sensitivityside = { 0, "controller_sensitivityside", "1", "movement multiplier" };
cvar_t controller_sensitivityup = { 0, "controller_sensitivityup", "1", "movement multiplier" };
cvar_t controller_sensitivitypitch = { 0, "controller_sensitivitypitch", "-1", "movement multiplier" };
cvar_t controller_sensitivityyaw = { 0, "controller_sensitivityyaw", "-1", "movement multiplier" };

cvar_t in_mouse = { CVAR_SAVE, "in_mouse", "1", "whether to use the mouse in windowed mode (fullscreen always does)" };

void IN_Shared_Init()
{

	Cvar_RegisterVariable(&joy_active);
	Cvar_RegisterVariable(&joy_detected);
	Cvar_RegisterVariable(&joy_enable);
	Cvar_RegisterVariable(&joy_index);
	Cvar_RegisterVariable(&joy_axisforward);
	Cvar_RegisterVariable(&joy_axisside);
	Cvar_RegisterVariable(&joy_axisup);
	Cvar_RegisterVariable(&joy_axispitch);
	Cvar_RegisterVariable(&joy_axisyaw);
	Cvar_RegisterVariable(&joy_deadzoneforward);
	Cvar_RegisterVariable(&joy_deadzoneside);
	Cvar_RegisterVariable(&joy_deadzoneup);
	Cvar_RegisterVariable(&joy_deadzonepitch);
	Cvar_RegisterVariable(&joy_deadzoneyaw);
	Cvar_RegisterVariable(&joy_sensitivityforward);
	Cvar_RegisterVariable(&joy_sensitivityside);
	Cvar_RegisterVariable(&joy_sensitivityup);
	Cvar_RegisterVariable(&joy_sensitivitypitch);
	Cvar_RegisterVariable(&joy_sensitivityyaw);
	Cvar_RegisterVariable(&controller_axisforward);
	Cvar_RegisterVariable(&controller_axisside);
	Cvar_RegisterVariable(&controller_axisup);
	Cvar_RegisterVariable(&controller_axispitch);
	Cvar_RegisterVariable(&controller_axisyaw);
	Cvar_RegisterVariable(&controller_deadzoneforward);
	Cvar_RegisterVariable(&controller_deadzoneside);
	Cvar_RegisterVariable(&controller_deadzoneup);
	Cvar_RegisterVariable(&controller_deadzonepitch);
	Cvar_RegisterVariable(&controller_deadzoneyaw);
	Cvar_RegisterVariable(&controller_sensitivityforward);
	Cvar_RegisterVariable(&controller_sensitivityside);
	Cvar_RegisterVariable(&controller_sensitivityup);
	Cvar_RegisterVariable(&controller_sensitivitypitch);
	Cvar_RegisterVariable(&controller_sensitivityyaw);

	Cvar_RegisterVariable(&in_mouse);
}

float IN_Joystate_GetAxis(const in_joystate_t* joystate, int axis, float sensitivity, float deadzone)
{
	float value;
	value = (axis >= 0 && axis < MAXJOYAXIS) ? joystate->axis[axis] : 0.0f;
	value = value > deadzone ? (value - deadzone) : (value < -deadzone ? (value + deadzone) : 0.0f);
	value *= deadzone > 0 ? (1.0f / (1.0f - deadzone)) : 1.0f;
	value = bound(-1, value, 1);
	return value * sensitivity;
}

static void IN_KeyEventForButton(qboolean oldbutton, qboolean newbutton, int key, double* timer)
{
	if (oldbutton)
	{
		if (newbutton)
		{
			if (realtime >= *timer)
			{
				Key_Event(key, 0, true);
				*timer = realtime + 0.1;
			}
		}
		else
		{
			Key_Event(key, 0, false);
			*timer = 0;
		}
	}
	else
	{
		if (newbutton)
		{
			Key_Event(key, 0, true);
			*timer = realtime + 0.5;
		}
	}
}

#if MAXJOYBUTTON != 36
#error this code must be updated if MAXJOYBUTTON changes!
#endif
static int joybuttonkey[MAXJOYBUTTON] =
{
	K_JOY1,
	K_JOY2,
	K_JOY3,
	K_JOY4,
	K_JOY5,
	K_JOY6,
	K_JOY7,
	K_JOY8, 
	K_JOY9,
	K_JOY10, 
	K_JOY11, 
	K_JOY12, 
	K_JOY13, 
	K_JOY14, 
	K_JOY15, 
	K_JOY16,
	K_AUX1, 
	K_AUX2, 
	K_AUX3, 
	K_AUX4, 
	K_AUX5,
	K_AUX6, 
	K_AUX7,
	K_AUX8, 
	K_AUX9, 
	K_AUX10, 
	K_AUX11, 
	K_AUX12, 
	K_AUX13, 
	K_AUX14, 
	K_AUX15, 
	K_AUX16, 
	K_JOY_UP, 
	K_JOY_DOWN,
	K_JOY_RIGHT, 
	K_JOY_LEFT
};

static int joybuttonkey360[] =
{
	K_CONTROLLER_DPAD_UP,
	K_CONTROLLER_DPAD_DOWN,
	K_CONTROLLER_DPAD_LEFT,
	K_CONTROLLER_DPAD_RIGHT,
	K_CONTROLLER_START,
	K_CONTROLLER_BACK,
	K_CONTROLLER_LEFT_THUMB,
	K_CONTROLLER_RIGHT_THUMB,
	K_CONTROLLER_LEFT_SHOULDER,
	K_CONTROLLER_RIGHT_SHOULDER,
	K_CONTROLLER_A,
	K_CONTROLLER_B,
	K_CONTROLLER_X,
	K_CONTROLLER_Y,
	K_CONTROLLER_LEFT_TRIGGER,
	K_CONTROLLER_RIGHT_TRIGGER,
	K_CONTROLLER_LEFT_THUMB_DOWN,
	K_CONTROLLER_LEFT_THUMB_UP,
	K_CONTROLLER_LEFT_THUMB_LEFT,
	K_CONTROLLER_LEFT_THUMB_RIGHT,
	K_CONTROLLER_RIGHT_THUMB_DOWN,
	K_CONTROLLER_RIGHT_THUMB_UP,
	K_CONTROLLER_RIGHT_THUMB_LEFT,
	K_CONTROLLER_RIGHT_THUMB_RIGHT,
};

double in_joybuttontimer[MAXJOYBUTTON];
void IN_ApplyJoyState(in_joystate_t* joystate)
{
	if (!joystate)
	{
		return;
	}
	int j;

	// if the active controller type changes
	// we should clear existing
	// inputs or else they may not be reset
	if (joystate->isController && !in_joystate.isController)
	{
		for (j = 0; j < MAXJOYBUTTON; j++)
		{
			IN_KeyEventForButton(in_joystate.button[j] != 0, false, joybuttonkey[j], &in_joybuttontimer[j]);
		}
		memset(&in_joystate, 0, sizeof(in_joystate));
	}

	if (!joystate->isController && in_joystate.isController)
	{
		for (j = 0; j < (int)(sizeof(joybuttonkey360) / sizeof(joybuttonkey360[0])); j++)
		{
			IN_KeyEventForButton(in_joystate.button[j] != 0, false, joybuttonkey360[j], &in_joybuttontimer[j]);
		}
		memset(&in_joystate, 0, sizeof(in_joystate));
	}
	

	if (joystate->isController)
	{
		// this is to make sure 
		// axes can be used as buttons
		// but here instead of per backend.
		joystate->button[14] = joystate->axis[4] > 0.5;  // left trigger
		joystate->button[15] = joystate->axis[5] > 0.5;  // right trigger
		joystate->button[16] = joystate->axis[1] < -0.5; // left thumb down
		joystate->button[17] = joystate->axis[1] > 0.5;  // left thumb up
		joystate->button[18] = joystate->axis[0] < -0.5; // left thumb left
		joystate->button[19] = joystate->axis[0] > 0.5;  // left thumb right
		joystate->button[20] = joystate->axis[3] < -0.5; // right thumb down
		joystate->button[21] = joystate->axis[3] > 0.5;  // right thumb up
		joystate->button[22] = joystate->axis[2] < -0.5; // right thumb left
		joystate->button[23] = joystate->axis[2] > 0.5;  // right thumb right

		for (j = 0; j < (int)(sizeof(joybuttonkey360) / sizeof(joybuttonkey360[0])); j++)
		{
			IN_KeyEventForButton(in_joystate.button[j] != 0, joystate->button[j] != 0, joybuttonkey360[j], &in_joybuttontimer[j]);
		}

		cl.cmd.forwardmove += IN_Joystate_GetAxis(joystate, controller_axisforward.integer, controller_sensitivityforward.value, controller_deadzoneforward.value) * cl_forwardspeed.value;
		cl.cmd.sidemove += IN_Joystate_GetAxis(joystate, controller_axisside.integer, controller_sensitivityside.value, controller_deadzoneside.value) * cl_sidespeed.value;
		cl.cmd.upmove += IN_Joystate_GetAxis(joystate, controller_axisup.integer, controller_sensitivityup.value, controller_deadzoneup.value) * cl_upspeed.value;
		cl.viewangles[0] += IN_Joystate_GetAxis(joystate, controller_axispitch.integer, controller_sensitivitypitch.value, controller_deadzonepitch.value) * cl.realframetime * cl_pitchspeed.value;
		cl.viewangles[1] += IN_Joystate_GetAxis(joystate, controller_axisyaw.integer, controller_sensitivityyaw.value, controller_deadzoneyaw.value) * cl.realframetime * cl_yawspeed.value;
	}
	else
	{
		for (j = 0; j < MAXJOYBUTTON; j++)
		{
			IN_KeyEventForButton(in_joystate.button[j] != 0, joystate->button[j] != 0, joybuttonkey[j], &in_joybuttontimer[j]);
		}

		cl.cmd.forwardmove += IN_Joystate_GetAxis(joystate, joy_axisforward.integer, joy_sensitivityforward.value, joy_deadzoneforward.value) * cl_forwardspeed.value;
		cl.cmd.sidemove += IN_Joystate_GetAxis(joystate, joy_axisside.integer, joy_sensitivityside.value, joy_deadzoneside.value) * cl_sidespeed.value;
		cl.cmd.upmove += IN_Joystate_GetAxis(joystate, joy_axisup.integer, joy_sensitivityup.value, joy_deadzoneup.value) * cl_upspeed.value;
		cl.viewangles[0] += IN_Joystate_GetAxis(joystate, joy_axispitch.integer, joy_sensitivitypitch.value, joy_deadzonepitch.value) * cl.realframetime * cl_pitchspeed.value;
		cl.viewangles[1] += IN_Joystate_GetAxis(joystate, joy_axisyaw.integer, joy_sensitivityyaw.value, joy_deadzoneyaw.value) * cl.realframetime * cl_yawspeed.value;
	}
	in_joystate = *joystate;
}
