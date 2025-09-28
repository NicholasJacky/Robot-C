struct Ball
{
	int x;
	int y;
	int width;
	int height;
	int xSpeed;
	int ySpeed;
}
struct Rectangle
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
//Create a struct for a Rectangle.
void initRect(Rectangle rect, int x, int y, int width, int height)
{
	rect.x = x;
	rect.y = y;
	rect.width = width;
	rect.height = height;
}

//Bounce a ball INSIDE the rectangle
void drawBox(Rectangle rect)
{
	drawRect(rect.x, rect.y, rect.x+rect.width, rect.y+rect.height);
}
void drawball(Ball bouncingBall)
{
	drawEllipse(bouncingBall.x,bouncingBall.y,bouncingBall.width+bouncingBall.x,bouncingBall.height+bouncingBall.y);
}

void updateBall(Ball ball, Rectangle mainRect)
{
		ball.x = ball.x+ball.xSpeed;
		ball.y = ball.y+ball.ySpeed;

		if (ball.x < mainRect.x)
		{
				ball.xSpeed = 1;
		}
		if (ball.x > mainRect.width-mainRect.x)
		{
			ball.xSpeed = -1;
		}
			if (ball.y > mainRect.height-mainRect.y)
		{
			ball.ySpeed = -1;
		}
			if (ball.y < mainRect.y)
		{
			ball.ySpeed = 1;
		}
}
task main()
{
		Rectangle mainRect;
		initRect(mainRect, 5, 5, 70, 50);
		Ball ball;
		initBall(ball, 20, 20, 10, 10, 1, 1);
	while (true)
	{
		eraseDisplay();

		updateBall(ball, mainRect);

		drawBox(mainRect);
		drawball(ball);
		delay(17);
	}
}
