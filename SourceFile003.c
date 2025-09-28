


struct Stuff
{
	int a;
	int b;
	int c;
};


task main()
{
	Stuff myStuff;
	myStuff.a = 3;



	displayTextLine(3,"%i", sizeof(Stuff));
}
