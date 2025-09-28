#pragma config(Sensor, S1,     touchSensor,    sensorTouch)
#pragma config(Sensor, S2,     trayTouch,      sensorTouch)
#pragma config(Sensor, S3,     colorSensor,    sensorColorNxtFULL)
#pragma config(Motor,  motorA,          tray,          tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorB,          lifter,        tmotorNXT, PIDControl, encoder)

task main()
{
		while (true)
	{
		motor[tray] = 30;
			wait1Msec(300);
			motor[lifter] = 50;
			wait1Msec(500);
	//	if ((TColors)SensorValue[colorSensor] == BLUECOLOR)
	//	{
	//		playSoundFile("Blue.rso");
	//		while(bSoundActive)
	//		{
	//		}
	//		clearSounds();

	//		motor[tray] = 100;
	//		wait1Msec(1000);
	//	}
	//}
	////motor[tray] = 50;
	//wait1Msec(940);
	//		playSound(soundBeepBeep);
	//		motor[lifter] = 50;
	//		wait1Msec(1000);
	//		motor[lifter] = 0;
	//		wait1Msec(1000);
	//	}
	//}
		}
}
