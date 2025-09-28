void a(int b, int c)
{
	b = c;
}


task main()
{
	int b = 5;
	int c = 100;

	a(b, c);

	displayTextLine(4, "%i", b);


}
