#pragma debuggerWindows("nxtLCDScreen");
#pragma debuggerWindows("debugStream");
//Create an array of size 10, randomly hold numbers from 1 to 100.
//	loop through the array and find the largest value in it.
//	Print all values on writeDebugStreamLine() and the largest on NXT Screen.
#define MaxArraySize 10
task main()
{
	clearDebugStream();

	int numberArray[MaxArraySize];

	for (int i = 0; i < MaxArraySize; i++)
	{
		numberArray[i] = random[100];
	}

	int smallestNumber = numberArray[0];
	int largestNumber = numberArray[0];

	for (int i = 1; i < MaxArraySize; i++)
	{
		if (numberArray[i] < smallestNumber)
		{
			smallestNumber = numberArray[i];
		}
	}

	for (int i = 1; i < MaxArraySize; i++)
	{
		if (numberArray[i] > largestNumber)
		{
			largestNumber = numberArray[i];
		}
	}


	for (int i = 0; i < MaxArraySize; i++)
	{
		if (numberArray[i] == largestNumber)
		{
			writeDebugStreamLine( "%i <----- largest",numberArray[i]);
		}
		else if (numberArray[i] == smallestNumber)
		{
			writeDebugStreamLine( "%i <----- smallest",numberArray[i]);
		}
		else
		{
			writeDebugStreamLine( "%i",numberArray[i]);
		}
	}
	displayTextLine(3,"%i",largestNumber);
	displayTextLine(5,"%i",smallestNumber);
}
