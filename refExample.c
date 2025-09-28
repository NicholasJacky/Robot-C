
#define DebugMode

enum MotorStates
{
	Idle,
	Move,
	Stop,
};

void changeMotorState(MotorStates& motorState, MotorStates newState)
{

#ifdef DebugMode
	string motorStates[] = {"Idle", "Move", "Stop"};

	writeDebugStreamLine("%s ---> %s", motorStates[motorState], motorStates[newState]);
#endif

	motorState = newState;
}

bool isDegreesReached(tMotor motorPort, int targetDegree)
{
	return abs(nMotorEncoder[motorPort]) >= abs(targetDegree);
}

void motorActions(MotorStates& motorState, bool shouldMove, tMotor motorPort, int power, int targetDegree)
{
		switch(motorState)
		{
			case Idle:
				if(shouldMove)
				{
					changeMotorState(motorState, Move);
				}
				break;

			case Move:
				motor[motorPort] = power;
				if(isDegreesReached(motorPort, targetDegree))
				{
					changeMotorState(motorState, Stop);
				}
				break;

			case Stop:
				motor[motorPort] = 0;
				changeMotorState(motorState, Idle);

			 break;
		}
}



task main()
{
#ifdef DebugMode
	clearDebugStream();
#endif

	time1[T1] = 0;

	MotorStates motorState = Idle;

	bool shouldMove = true;

	while(true)
	{
		if(time1[T1] > 1000)
		{
			shouldMove = false;
		}
		motorActions(motorState, shouldMove, motorB, -50, 10);
	}

}
