#pragma config(Sensor, S1,     dumperTouch,    sensorTouch)
#pragma config(Sensor, S2,     sorterTouch,    sensorTouch)
#pragma config(Sensor, S3,     colorSensor,    sensorColorNxtFULL)
#pragma config(Motor,  motorB,          dumpingMotor,  tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorC,          sortingMotor,  tmotorNXT, PIDControl, encoder)

#define DebugMode
#pragma debuggerWindows("debugStream")

#define OFFLOAD_POWER 90
#define SORTER_POWER 80
#define MOVE_TO_DETECTION 200
#define SORT_TURN_AMMOUNT 90

enum tDetectionStates
{
	Touched,
	NotTouched,
};

void changeSortingState(tDetectionStates& tdetectionstates, tDetectionStates newState)
{
#ifdef DebugMode
	string robotState[] = {"Touched", "NotTouched"};
	writeDebugStreamLine("%s --> %s", robotState[tdetectionstates], robotState[newState]);
#endif
	tdetectionstates = newState;
}

void resetDumperEncoder()
{
	nMotorEncoder(dumpingMotor) = 0;
}

bool hasDumperReached(int deg)
{
	if (nMotorEncoder(dumpingMotor) > deg)
	{
		resetDumperEncoder();
		return true;
	}
	return false;
}

bool hasSorterReached(int deg)
{
	if (nMotorEncoder(sortingMotor) > deg)
	{
		resetDumperEncoder();
		return true;
	}
	return false;
}

void moveToColor()
{
	switch(SensorValue[colorSensor])
	{
		case REDCOLOR:
		{
			writeDebugStreamLine("Color", SensorValue[colorSensor]);
		}
		break;
		case BLUECOLOR:
		{
			hasSorterReached(SORT_TURN_AMMOUNT);
		}
		break;
		case GREENCOLOR:
		{
			hasSorterReached(SORT_TURN_AMMOUNT*2);
		}
		break;
		case YELLOWCOLOR:
		{
			hasSorterReached(-SORT_TURN_AMMOUNT);
		}
		break;
	}
}

void runRobot(tDetectionStates tdetectionstates)
{
	switch(tdetectionstates)
	{
		case Touched:
		{
			motor[dumpingMotor] = OFFLOAD_POWER;
			if (hasDumperReached(MOVE_TO_DETECTION))
			{
				moveToColor();
			}
			changeSortingState(tdetectionstates, NotTouched);
		}
		break;
		case NotTouched:
		{
			motor[dumpingMotor] = OFFLOAD_POWER;
			if (SensorValue[dumperTouch] == 1)
			{
				changeSortingState(tdetectionstates, Touched);
			}
			motor[dumpingMotor] = 0;
		}
		break;
	}
}

task main()
{
	tDetectionStates tdetectionstates;
	while(true)
	{
		runRobot(tdetectionstates);
	}
}
