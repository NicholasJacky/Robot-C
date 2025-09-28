

int number = 0;



#include "RandomIncludeFile.h"

void doStuff(int number)
{
	number = number;
}

task main()
{

	number = 15;

	doStuff();
	doStuff(5);

	displayTextLine(3, "%i", number);

}
