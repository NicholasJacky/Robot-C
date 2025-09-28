struct Ball
{
	int x;
	int y;
	int width;
	int height;
	int xSpeed;
	int ySpeed;
}

struct Box
{
	int x;
	int y;
	int width;
	int height;
}

void initBall(Ball bouncingBall, int x, int y, int width, int height, int ySpeed, int xSpeed)
{
	bouncingBall.x = x;
	bouncingBall.y = y;
	bouncingBall.width = width;
	bouncingBall.height = height;
	bouncingBall.xSpeed = xSpeed;
	bouncingBall.ySpeed = ySpeed;
}
void initBox(Box backgroundBox, int x, int y, int width, int height)
{
	 backgroundBox.x = x;
	 backgroundBox.y = y;
	 backgroundBox.width = width;
	 backgroundBox.height = height;
}
void drawBall(Ball bouncingBall)
{
	drawEllipse(bouncingBall.x, bouncingBall.y, bouncingBall.x + bouncingBall.width, bouncingBall.y + bouncingBall.height);
}
void drawBox(Box backgroundBox)
{
	drawRect(backgroundBox.x, backgroundBox.y, backgroundBox.x + backgroundBox.width, backgroundBox.y + backgroundBox.height);
}
void updateBall(Box backgroundBox, Ball bouncingBall)
{
	bouncingBall.x = bouncingBall.x+bouncingBall.xSpeed;
	bouncingBall.y = bouncingBall.y+bouncingBall.ySpeed;
	if (bouncingBall.x + bouncingBall.width >= backgroundBox.x + backgroundBox.width)
	{
		bouncingBall.xSpeed = -abs(bouncingBall.xSpeed);
	}
	else if (bouncingBall.x <= backgroundBox.x )
	{
		bouncingBall.xSpeed = abs(bouncingBall.xSpeed);
	}
	if (bouncingBall.y+ bouncingBall.height >= backgroundBox.y + backgroundBox.height)
	{
		bouncingBall.ySpeed = -abs(bouncingBall.ySpeed);
	}
	else if (bouncingBall.y <= backgroundBox.y)
	{
		bouncingBall.ySpeed = abs(bouncingBall.ySpeed);
	}
}
task main()
{
	Ball bouncingBall;
	Box backgroundBox;
	initBall(bouncingBall, 20, 20, 5, 5, 1, 1);
	initBox(backgroundBox, 5, 5, 60, 50);
	while(true)
	{
		eraseDisplay();
		updateBall(backgroundBox, bouncingBall);
		drawBox(backgroundBox);
		drawBall(bouncingBall);
		delay(17);
	}




}
