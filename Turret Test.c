#pragma config(Motor,  motorB,          dialMotor,     tmotorNXT, PIDControl, encoder)
task main()
{
	motor[dialMotor] = 100;
}
