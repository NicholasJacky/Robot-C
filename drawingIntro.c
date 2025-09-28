void drawHouse()
{
		drawRect(1,1,30,30);
	drawLine(1,30,15,50);
	drawLine(30,30,15,50);
	drawRect(15,1,25,15);
	setPixel(23,8);
	drawRect(3,17,14,27);
	drawLine(9,17,9,27);
	drawLine(3,22,14,22);
}
task main()
{
	int x = 80;
	int y = 3;
	int width = 10;
	int height = 10;
	int speed = 1;
	int speed1 = 1;
	while(true)
	{
		eraseDisplay();
		drawHouse();
		y=y+speed;
		fillEllipse(x,y,x+width,y+height);
		delay(17);
		if (y+height >= 63)
		{
			speed = -1;
		}
		if (y <= 0)
		{
			speed = 1;
		}
		if (x+width >= 99)
		{
			speed1 = -1;
		}
		if (y <= 1)
		{
			speed1 = 1;
		}
	}


	fillEllipse(x,y,x+width,y+height);
//drawRect(10,10,30,20);
//drawEllipse(1,1,99,10);
//drawLine(10,10,30,30);
//setPixel(10,10);
}
