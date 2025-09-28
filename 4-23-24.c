#pragma config(Sensor, S3,     lightSensor,    sensorLightActive)
#pragma config(Sensor, S4,     sonarSensor,    sensorSONAR)
#pragma config(Motor,  motorB,          rightMotor,    tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorC,          leftMotor,     tmotorNXT, PIDControl, encoder)
/*
Follow the line forever
start with a light sensor value of 37, then slowly increase it by 5 every 500 miliseconds.


*/
void motorPower(int leftPower, int rightPower)
{
	motor[leftMotor] = leftPower;
	motor[rightMotor] = rightPower;
}
task main()
{
	int ammount = 37;
	time1[T1] = 0;

	while(true)
	{
		if(time1[T1] >= 500	)
		{
			ammount += 1 ;
			time1[T1] = 0;
		}

		motorPower(ammount-SensorValue[lightSensor],20);


		//if(SensorValue[lightSensor] <= ammount)
		//{
		//	motor[leftMotor] = 75;
		//	motor[rightMotor] = 0;
		//}
		//else
		//{
		//	motor[rightMotor] = 75;
		//	motor[leftMotor] = 0;

		//}
	}
}
