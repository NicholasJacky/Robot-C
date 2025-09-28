task main()
{
	int loopCounter = 0;
	while(loopCounter < 2 )
	{
		motor[motorB] = 100;
		motor[motorC] = 100;
		wait1Msec(500);

		motor[motorB] = -100;
		motor[motorC] = -100;
		wait1Msec(500);

		loopCounter = loopCounter + 1;
	}

}
