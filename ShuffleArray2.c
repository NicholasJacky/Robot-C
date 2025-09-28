#define MaximumAmmount 10
#pragma debuggerWindows("nxtLCDScreen");
#pragma debuggerWindows("debugStream");

task main()
{
	clearDebugStream();
	int shuffleArray[MaximumAmmount];
	for (int i = 0; i < MaximumAmmount; i++)
	{
		shuffleArray[i] = i;
	}
	for (int i = 0; i < MaximumAmmount; i++)
	{
		int tempVaue = shuffleArray[i];
		int randInt = random[MaximumAmmount-1-i]+i;
		shuffleArray[i] = shuffleArray[randInt];
		shuffleArray[randInt] = tempVaue;

	}
	for (int i = 0; i < MaximumAmmount; i++)
	{
		writeDebugStreamLine( "%i",shuffleArray[i]);
	}
}
