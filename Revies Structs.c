#pragma debuggerWindows("nxtLCDScreen");
#pragma debuggerWindows("debugStream");

#define MaxArraySize 10 //defines the array size for the program.

task main()
{
	//int arrayData[MAX_ARRAY_SIZE];

	//for(int index = 0; index < MAX_ARRAY_SIZE; index++)
	//{
	//	arrayData[index] =  0;
	//}

	//int arrayData[MAX_ARRAY_SIZE] = {-34,3,5,35,4};

	//arrayData[0] = -34;


	//arrayData[3] = 343;


	//Create an array of type int called 'xPosData' it will hold 50 numbers.
	//Create an array of type int called 'yPosData' it will hold 50 numbers.

	//give each value in xPosdata a random number from 0 to 99
	//give each value in yPosdata a random number from 0 to 63


	//random[max - min] + min;

	/////////////////////////////////////////////////////////////////////////////////

	//int randX;
	//int randY;
	//int xAxisArray[MaxArraySize];
	//int yAxisArray[MaxArraySize];
	//for (int i = 0; i < MaxArraySize; i++)
	//{
	//	randX = random[99];
	//	xAxisArray[i] =  randX;
	//}
	//for (int i = 0; i < MaxArraySize; i++)
	//{
	//	randY = random[99];
	//	yAxisArray[i] =  randY;
	//}
	//fillRect(0,0,99,63);
	//for (int i = 0; i < MaxArraySize; i++)
	//{
	//	clearPixel(xAxisArray[i],yAxisArray[i]);
	//}

	//////////////////////////////////////////////////////////////////////////////////////////

	/*
	Create an array of size 10, randomly hold numbers from 1 to 100.
	loop through the array and find the largest value in it.
	Print all values on writeDebugStreamLine() and the largest on NXT Screen.

	*/

	//TO DO: Fix finding largest vlaue.

	clearDebugStream();
	int biggest;
	int numberArray[MaxArraySize];
	for (int i = 0; i < MaxArraySize; i++)
	{
		numberArray[i] =  random[100];
		writeDebugStreamLine( "%i",numberArray[i]);
	}
	for (int i = 0; i < MaxArraySize-1; i++)
	{
		if (numberArray[i] > numberArray[i]+1)
		{
			biggest = numberArray[i];
		}
	}

	displayTextLine(3,"%i",biggest);
}
