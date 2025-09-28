#define MaximumAmmount 200
#define ArrayAmmount 100
task main()
{
	int array100[100];
	ubyte array200[200];
	for(int i =0; i < MaximumAmmount; i++)
	{
		array200[i] = i;
	}
	for(int i =0; i < MaximumAmmount; i++)
	{
		int tempVaue = array200[i];
		int randInt = random[MaximumAmmount-1-i]+i;
		array200[i] = array200[randInt];
		array200[randInt] = tempVaue;
	}
	for(int i =0; i < ArrayAmmount; i++)
	{
		array100[i] = array200[i];
		writeDebugStreamLine( "%i",array100[i]);
	}
}
