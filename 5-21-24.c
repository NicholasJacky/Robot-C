struct Ball
{
	int x;
	int y;
	int width;
	int height;
	int xSpeed;
	int ySpeed;
}



task main()
{


	Ball bigBall;
	bigBall.x = 5;
	bigBall.y = 30;



	int x = 5;
	int y = 30;
	int width = 10;
	int height = 10;
	int yspeed = 1;
	int xspeed = 1;

	int Rectx = 50;
	int Recty = 20;
	int Rectwidth = 10;
	int Rectheight = 10;
	int Rectyspeed = 1;
	int Rectxspeed = 1;

	int linex = 50;
	int liney = 0;
	int length = 63;
	while(true)
	{
		eraseDisplay();
		fillEllipse(x,y,x+width,y+height);
		fillRect(Rectx,Recty,Rectx+Rectwidth,Recty+Rectheight);
		drawLine(linex,liney,linex,liney+length);
		y=y+yspeed;
		x=x+xspeed;
		Recty=Recty+Rectyspeed;
		Rectx=Rectx+Rectxspeed;
		if (y+height >= 63)
		{
			yspeed = -1;
		}
		if (y <= 0)
		{
			yspeed = 1;
		}
		delay(17);
		if (x+width >= 50)
		{
			xspeed = -1;
		}
		if (x <= 0)
		{
			xspeed = 1;
		}
		if (Recty+Rectheight >= 63)
		{
			Rectyspeed = -1;
		}
		if (Recty <= 0)
		{
			Rectyspeed = 1;
		}
		delay(17);
		if (Rectx+Rectwidth >= 99)
		{
			Rectxspeed = -1;
		}
		if (Rectx <= 51)
		{
			Rectxspeed = 1;
		}
	}
}
