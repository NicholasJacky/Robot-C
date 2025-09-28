#pragma config(Motor,  motorA,          shootingMotor, tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorB,          dialMotor,     tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorC,          turretMotor,   tmotorNXT, PIDControl, encoder)

#define DebugMode

#define POWER 50
#define DIALRATIO 3
#define TURNINGRATIO 5
enum TurretStates
{
	ManualMoving,
	ManualIdle,
	Auto,
};
struct Encoder
{
	int dialMotorEncoder;
	int turretMotorEncoder;
}
struct TurretData
{
	TurretStates turretStates;
}
void changeMotorState(TurretStates& turretStates, TurretStates newState)
{
#ifdef DebugMode
	string robotState[] = {"ManualMoving", "ManualIdle", "Auto"};
	writeDebugStreamLine("%s ---> %s", robotState[turretStates], robotState[newState]);
#endif
	turretStates = newState;
}
void initRobotData(TurretData& turretData)
{
	turretData.turretStates = ManualMoving;
}
struct Button
{
	TNxtButtons selected;
	bool wasPressed;
}
bool pressed(Button button)
{
	if (nNxtButtonPressed == button.selected)
	{
		return true;
	}
	return false;
}
void initButton(Button button, TNxtButtons buttonToPress)
{
	button.selected = buttonToPress;
	button.wasPressed = false;
}
bool hasDegreesReached (int distance)
{
	if (abs(nMotorEncoder[turretMotor]*TURNINGRATIO) > abs(distance)*DIALRATIO)
	{
		return true;
	}
	return false;
}
void moveTurretManual(int power)
{
	motor[turretMotor] = power;
}
//bool hasTurretTurned(Timer timer, TurretData turretData)
//{

//	if (nMotorEncoder[turnMotor]*DIALRATIO > nMotorEncoder[turretMotor]*TURNINGRATIO)
//	{
//		return
//	}
//}

void reset()
{
	nMotorEncoder[dialMotor] = 0;
	nMotorEncoder[turretMotor] = 0;
	motor[turretMotor] = 0;
}
void runRobot(TurretData turretData, Encoder encoder, Button button)
{
	switch(turretData.turretStates)
	{
	case ManualMoving:
		moveTurretManual(POWER);
		if (hasDegreesReached(1239192))
		{
			reset();
			writeDebugStreamLine("Turn finished");
			changeMotorState(turretData.turretStates, ManualIdle);
		}
		break;
	case ManualIdle:
		//if(nMotorEncoder[dialMotor] != 0)
		//{
		//	writeDebugStreamLine("dialMoved");
		//	changeMotorState(turretData.turretStates, ManualMoving);
		//}
		break;

	}
}

task main()
{
	clearDebugStream();
	Encoder encoder;
	Button button;
	TurretData turretData;
	initRobotData(turretData);
	initButton(button, kEnterButton);
	reset();
	while(true)
	{
		runRobot(turretData, encoder, button);
	}
}
