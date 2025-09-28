/*

 create a boolean function called isMotorMoving,
 the function should check if the nMotorencoder of a given motor, (tMotor data type) has moved more than 5 degres
 in the span of 1/2 a second. if not, retun false if it does, return true.

 NOTE: Use an if statement that checks when the time has passed before you reset to 0.

*/
//bool isMotorMoving(tMotor)
//while true
//{
//	time1[T1] = 0;
//	if (abs(nMotorEncoder[tMotor]) > 5 && time1[T1] <= 500)
//	{
//		return false;
//	}
//	else
//	{
//		return true;
//	}
//}


bool isMotorMoving(tMotor curentMotor, int currentDegrees,int degreeLimit)
{
	int degreesMoved = abs(nMotorEncoder[curentMotor]) - currentDegrees ;

	if(time1[T1] > 500 && abs(degreesMoved) <= degreeLimit)
	{
		time1[T1] = 0;
		return false;
	}

	return true;
}



task main()
{
}
