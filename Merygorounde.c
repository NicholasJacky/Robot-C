#pragma config(Motor,  motorB,          speedIndicator, tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorC,          timeshow,      tmotorNXT, PIDControl, encoder)

task main()
{
	bFloatDuringInactiveMotorPWM = true;
	time1[T1] = 0;
	while(time1[T1] <= 2000)
	{
		motor[timeshow] = 10;
		motor[speedIndicator] = -20;
	}
		motor[timeshow] = 0;
		motor[speedIndicator] = 0;

	//resetEncoders.



}
