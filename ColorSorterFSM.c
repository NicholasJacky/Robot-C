#pragma config(Sensor, S4,     HopperTouch,    sensorTouch)
#pragma config(Sensor, S3,     sorterTouch,    sensorTouch)
#pragma config(Sensor, S2,     colorSensor,    sensorColorNxtFULL)
#pragma config(Motor,  motorB,          dumpingMotor,  tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorC,          sortingMotor,  tmotorNXT, PIDControl, encoder)

#define DebugMode
#pragma debuggerWindows("debugStream")

#define TURN_POWER 30
#define OFFLOAD_POWER 35
#define SORTER_POWER 25
#define MOVE_TO_DETECTION 360
#define DISPENSE_BALLS 500
#define SORT_TURN_AMMOUNT 85

enum DetectionState
{
	Start,
	MoveToScan,//        <
	ReadColor,
	MoveToDispense,//     /
	Dispense,//     wait /
};

enum MoveToScanState
{
	MoveToTouch,
	TiltTray,
	Wait,
};

enum TrayState
{
		Pause,
		MoveColor,
		GoBack,
};

const string ColorStrings[7]=
{
	"Null",
	"BLACKCOLOR",
  "BLUECOLOR",
  "GREENCOLOR",
  "YELLOWCOLOR",
  "REDCOLOR",
  "WHITECOLOR"
};

struct ColorSorter
{
	DetectionState detectionState;
	MoveToScanState scanState;
	TrayState trayState;
	TColors colorSeen;
}

void changeSortingState(DetectionState& detectionState, DetectionState newState)
{
#ifdef DebugMode
	string robotState[] = {"Start", "MoveToScan", "ReadColor", "MoveToDispense", "Dispense"};
	writeDebugStreamLine("%s --> %s", robotState[detectionState], robotState[newState]);
#endif
	detectionState = newState;
}

void changeSortingState(MoveToScanState& moveToScanState, MoveToScanState newState)
{
#ifdef DebugMode
	string robotState[] = {"MoveToTouch", "TiltTray", "Wait"};
	writeDebugStreamLine("%s --> %s", robotState[moveToScanState], robotState[newState]);
#endif
	moveToScanState = newState;
}

void changeSortingState(TrayState& trayStates, TrayState newState)
{
#ifdef DebugMode
	string robotState[] = {"MoveToTouch", "TiltTray", "Wait"};
	//writeDebugStreamLine("%s --> %s", robotState[trayStates], robotState[newState]);
#endif
	trayStates = newState;
}

const int movementAmmount[7] = { 0, 0, SORT_TURN_AMMOUNT, 2*SORT_TURN_AMMOUNT, 0, -SORT_TURN_AMMOUNT, 0, };

int directionSGN(int amount)
{
	return sgn(amount);
}
void resetEncoder(tMotor motorType)
{
	nMotorEncoder[motorType] = 0;
}

bool hasDistanceReached(tMotor motorPort, int deg)
{
	if (abs(nMotorEncoder[motorPort]) > abs(deg))
	{
		return true;
	}
	return false;
}

bool hasMovedToColor(TColors colorSeen)  // cant spell amount :(
{
	//TColors colorSeen = (TColors)SensorValue[colorSensor];
  //writeDebugStreamLine("MovingToColor");
	int motorPower = SORTER_POWER * directionSGN(movementAmmount[colorSeen]);
	displayTextLine(3,"SGN %i", directionSGN(movementAmmount[colorSeen]*90));
	displayTextLine(2,"MoveAmount %i", movementAmmount[colorSeen]);
	displayTextLine(1,"motorPower %i", motorPower);
	if (hasDistanceReached(sortingMotor, movementAmmount[colorSeen]))
	{
		motor[sortingMotor] = 0;
		return true;
	}

	motor[sortingMotor] = motorPower;
	displayTextLine(4, "Power %i", nMotorEncoder[sortingMotor]);// please debug
	return false;
}

void initScanStates(MoveToScanState& moveToScanState)
{
	 moveToScanState = MoveToTouch;
}

void inidetectionStates(DetectionState& detectionState)
{
	detectionState = Start;
}

void initTrayStates(TrayState& trayState)
{
	trayState = Pause;
}

bool hasMovedToScan(MoveToScanState& tScanState)
{
	switch(tScanState)
	{
		case MoveToTouch:
		{
			motor[dumpingMotor] = OFFLOAD_POWER;
			if (SensorValue[HopperTouch] == 1)
			{
				resetEncoder(dumpingMotor);
				changeSortingState(tScanState, TiltTray);
			}
		}
		break;

		case TiltTray:
		{
			if (hasDistanceReached(dumpingMotor, MOVE_TO_DETECTION))
			{
				motor[dumpingMotor] = 0;
				time1[T1] = 0;
				changeSortingState(tScanState, Wait);
				resetEncoder(dumpingMotor);

			}
		}
		break;
		case Wait:
		{
			if (time1[T1] >= 500)
			{
				changeSortingState(tScanState, MoveToTouch);

				return true;
			}
		}
		break;
	}
	return false;
}

void runStates(ColorSorter colorsorter)
{
	DetectionState& detectionState = colorsorter.detectionState;
	MoveToScanState& scanState = colorsorter.scanState;
	TrayState& trayState = colorsorter.trayState;
	TColors& colorSeen = colorsorter.colorSeen;


	switch(trayState)
	{
		case Pause:
		{
				//writeDebugStreamLine("PAUSE");
		}
		break;
		case MoveColor:
		{
			if (hasMovedToColor(colorSeen))
			{

				writeDebugStreamLine("%s", ColorStrings[colorSeen]);
				writeDebugStreamLine("%i", colorSeen);

				if (time1[T3] >= 1500)
				{
					//displayTextLine(1,"there %i", nMotorEncoder[sortingMotor]);
					resetEncoder(sortingMotor);
					changeSortingState(trayState, GoBack);
				}
			}
			else
			{
				time1[T3] = 0;
			}
		}
		break;
		case GoBack:
		{

			int backPower = -sgn(movementAmmount[colorSeen]);
			//writeDebugStreamLine("%i", nMotorEncoder[sortingMotor]);
			motor[sortingMotor] = backPower *TURN_POWER;
			 if (hasDistanceReached(sortingMotor, movementAmmount[colorSeen]))
			 {
			   //displayTextLine(2,"back %i", nMotorEncoder[sortingMotor]);
			   motor[sortingMotor] = 0;
			   resetEncoder(sortingMotor);
			   changeSortingState(detectionState, MoveToScan);
			   changeSortingState(trayState, Pause);
			 }
		}
		break;
	}

	//---------------------------------------------
	switch(detectionState)
	{
		case Start:
		{
			resetEncoder(dumpingMotor);
			resetEncoder(sortingMotor);
			changeSortingState(detectionState, MoveToScan);
		}
		break;
		case MoveToScan:
		{

			if (hasMovedToScan(scanState))
			{
				changeSortingState(detectionState, ReadColor);
				time1[T2] = 0;
			}
		}
		break;
		case ReadColor:
		{


			if (time1[T2] >= 1000)
			{
				colorSeen = (TColors)SensorValue[colorSensor];
				TColors debugColorSeen = colorSeen;
				writeDebugStreamLine("%s", ColorStrings[colorSeen]);
				writeDebugStreamLine("%i", ColorStrings[colorSeen]);

				changeSortingState(trayState, MoveColor);
				changeSortingState(detectionState, Dispense);

			}
		}
		break;
		case Dispense:
		{
			motor[dumpingMotor] = OFFLOAD_POWER;
			if(hasDistanceReached(dumpingMotor, DISPENSE_BALLS))
			{
				motor[dumpingMotor] = 0;
				changeSortingState(detectionState, MoveToScan);
			}
		}
		break;
	}
}

task main()
{
	ColorSorter sorter;
	initScanStates(sorter.scanState);
	inidetectionStates(sorter.detectionState);
	initTrayStates(sorter.trayState);

	while(true)
	{
		runStates(sorter);
		//writeDebugStreamLine("%i", nMotorEncoder[sortingMotor]);
	}
}
