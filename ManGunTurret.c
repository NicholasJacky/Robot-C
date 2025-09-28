#pragma config(Sensor, S1,     shootButton,    sensorTouch)
#pragma config(Motor,  motorA,          shootingMotor, tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorB,          dialMotor,     tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorC,          turretMotor,   tmotorNXT, PIDControl, encoder)
#define DebugMode
#pragma debuggerWindows("debugStream")

#define POWER 100
#define DIAL_RATIO 7
#define TURNING_RATIO 3
#define TURRET_POWER_RATIO 2.33
#define OSCILATE 250
#define SHOOT_AMOUNT 360
enum tTurretStates
{
	ManualMoving,
	ManualIdle,
	Auto,
};

enum tAutoStates
{
	TurnLeft,
	TurnRight,
	ManualWaitingForTurretLeft,
	ManualWaitingForTurretRight,
};

enum tShotingStates
{
	shooting,
	idle,
};

struct tEncoder
{
	int previousDeg;
	int currentDeg;
	tMotor motorPort;
}

struct tTurret
{
	tTurretStates turretState;
	tAutoStates autoState;
	tEncoder encoder;
}

struct tShooter
{
	tShotingStates tshootingstates;
	tEncoder encoder;
}
struct tDial
{
	tEncoder encoder;
}

struct Button
{
	TNxtButtons selected;
	bool wasPressed;
}

void changeMotorState(tTurretStates& turretStates, tTurretStates newState)
{
	//conditional compilateion conditional compilateion conditional compilateion conditional compilateion conditional compilateion conditional compilateion conditional compilateion conditional compilateion
#ifdef DebugMode
	string robotState[] = {"ManualMoving", "ManualIdle", "Auto"};
	writeDebugStreamLine("%s ---> %s", robotState[turretStates], robotState[newState]);
#endif
	turretStates = newState;
}

void changeMotorState(tAutoStates& tautostates, tAutoStates newState)
{
	//conditional compilateion conditional compilateion conditional compilateion conditional compilateion conditional compilateion conditional compilateion conditional compilateion conditional compilateion
#ifdef DebugMode
	string robotState[] = {"TurnLeft", "TurnRight", "ManualWaitingForTurretLeft", "ManualWaitingForTurretRight"};
	writeDebugStreamLine("%s ---> %s", robotState[tautostates], robotState[newState]);
#endif
	tautostates = newState;
}

void initEncoder(tEncoder& encoder, tMotor pickAMotor)
{
	encoder.motorPort = pickAMotor;
	encoder.previousDeg = 0;
	encoder.currentDeg = 0;
}

void resetEncoder(tEncoder encoder)
{
	encoder.previousDeg = nMotorEncoder[encoder.motorPort];
	displayTextLine(encoder.motorPort + 1, "%i", encoder.previousDeg);
}

int getEncoderVal(tEncoder encoder)
{
	encoder.currentDeg = nMotorEncoder[encoder.motorPort] - encoder.previousDeg;

	displayTextLine(encoder.motorPort, "%i", encoder.currentDeg);
	return encoder.currentDeg;
}

void initDial(tDial& dial)
{
	initEncoder(dial.encoder, dialMotor);
}

void initTurret(tTurret& turret, tTurretStates intialState)
{
	turret.turretState = intialState;
	initEncoder(turret.encoder,turretMotor);
}
void initShooter(tShooter& shooter)
{
	initEncoder(shooter.encoder,shootingMotor);
	shooter.tshootingstates = idle;
}

bool pressed(Button button)
{
	if (nNxtButtonPressed == button.selected)
	{
		return true;
	}
	return false;
}

bool pressed(tSensors sensorPort)
{
	if (SensorValue[sensorPort] == 1)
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

bool hasDegreesReachedTurret (int distance, tTurret turret)
{
	if (abs(getEncoderVal(turret.encoder) * TURNING_RATIO) > abs((distance) * DIAL_RATIO))
	{
		return true;
	}
	return false;
}

void moveTurretManual(int power)
{
	motor[turretMotor] = power;
}

bool isBumped(Button button)
{
	if (pressed(button))
	{
		button.wasPressed = true;
	}
	else if (button.wasPressed)
	{
		button.wasPressed = false;
		return true;
	}
	return false;
}

bool hasShootReached(int deg, tShooter shooter)
{
	if (getEncoderVal(shooter.encoder) > deg)
	{
		resetEncoder(shooter.encoder);
		return true;
	}
	return false;
}

void shootTurret(tShooter shooter, Button button)
{
	switch(shooter.tshootingstates)
	{
		case shooting:
		{
			if (!hasShootReached(SHOOT_AMOUNT, shooter))
			{
				motor[shootingMotor] = 100;
			}
			shooter.tshootingstates = idle;
			break;
		}
		case idle:
		{
			if (hasShootReached(SHOOT_AMOUNT, shooter))
			{
				motor[shootingMotor] = 0;
			}
			if (pressed(shootButton))
			{
				shooter.tshootingstates = shooting;
			}
			break;
		}
	}
}

void autoProgram(tTurret turret, tDial dial)
{
	switch(turret.autoState)
	{
		case TurnLeft://-----------
		{
			bool isDialReached = abs(getEncoderVal(dial.encoder)) >= OSCILATE*TURNING_RATIO;
			bool isTurretReached = abs(getEncoderVal(turret.encoder)) >= OSCILATE*DIAL_RATIO;
			if (!isDialReached)
			{
				motor[dial.encoder.motorPort] = POWER;
			}
			else
			{
				motor[dial.encoder.motorPort] = 0;
			}
			if (!isTurretReached)
			{
				motor[turret.encoder.motorPort] = -POWER;
			}
			else
			{
				motor[turret.encoder.motorPort] = 0;
			}
			if(isDialReached&&isTurretReached)
			{
				motor[dial.encoder.motorPort] = 0;
				motor[turret.encoder.motorPort] = 0;
				resetEncoder(turret.encoder);
				resetEncoder(dial.encoder);
				changeMotorState(turret.autoState, TurnRight);
			}
			break;
		}
		case TurnRight://-----------
		{
			bool isDialReached = abs(getEncoderVal(dial.encoder)) >= OSCILATE*TURNING_RATIO;
			bool isTurretReached = abs(getEncoderVal(turret.encoder)) >= OSCILATE*DIAL_RATIO;
			if (!isDialReached)
			{
				motor[dial.encoder.motorPort] = -POWER;
			}
			else
			{
				motor[dial.encoder.motorPort] = 0;
			}
			if (!isTurretReached)
			{
				motor[turret.encoder.motorPort] = POWER;
			}
			else
			{
				motor[turret.encoder.motorPort] = 0;
			}
			if(isDialReached&&isTurretReached)
			{
				motor[dial.encoder.motorPort] = 0;
				motor[turret.encoder.motorPort] = 0;
				resetEncoder(turret.encoder);
				resetEncoder(dial.encoder);
				changeMotorState(turret.autoState, TurnLeft);
			}
			break;
		}
	}
}
void runRobot(tTurret turret, Button button, tDial dial)
{
	switch(turret.turretState)
	{
		case ManualMoving:
		{
			int dialEncoderVal = getEncoderVal(dial.encoder);
			int direction = sgn(dialEncoderVal);
			moveTurretManual(-POWER * direction);

			if (hasDegreesReachedTurret(dialEncoderVal, turret))
			{
				resetEncoder(turret.encoder);
				resetEncoder(dial.encoder);
				motor[turret.encoder.motorPort] = 0;
				changeMotorState(turret.turretState, ManualIdle);
			}
			break;
		}
		case ManualIdle:
		{
			if(getEncoderVal(dial.encoder) != 0)
			{
				changeMotorState(turret.turretState, ManualMoving);
			}
			if (isBumped(button))
			{
				changeMotorState(turret.turretState, Auto);
			}
			break;
		}
		case Auto:
		{
			autoProgram(turret, dial);
			if (isBumped(button))
			{
				motor[turret.encoder.motorPort] = 0;
				motor[dial.encoder.motorPort] = 0;
				resetEncoder(dial.encoder);
				resetEncoder(turret.encoder);
				changeMotorState(turret.turretState, ManualIdle);
			}
			break;
		}
	}
}

task main()
{
	clearDebugStream();
	Button button;
	tTurret turret;
	tDial dial;
	tShooter shooter;
	initTurret(turret, ManualIdle);
	initButton(button, kEnterButton);
	initDial(dial);
	initShooter(shooter);


	while(true)
	{
		bFloatDuringInactiveMotorPWM = true;
		runRobot(turret, button, dial);
		shootTurret(shooter, button);
	}
}
