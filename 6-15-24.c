struct Ball
{
	int x;
	int y;
	int width;
	int height;
	int xSpeed;
	int ySpeed;
}
void updateBall(Ball ball)
{
	ball.x = ball.x + ball.xSpeed;
	ball.y = ball.y + ball.ySpeed;
	if (ball.y <= 0)
	{
		ball.ySpeed = ball.ySpeed*-1;
	}
	else if (ball.y+ball.height >= 63 )
	{
		ball.ySpeed = ball.ySpeed*-1;
	}
	else if (ball.x <= 0)
	{
		ball.xSpeed = ball.xSpeed*-1;
	}
	else if (ball.x+ball.width >= 99)
	{
		ball.xSpeed = ball.xSpeed*-1;
	}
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
void drawball(Ball bouncingBall)
{
	drawEllipse(bouncingBall.x,bouncingBall.y,bouncingBall.width+bouncingBall.x,bouncingBall.height+bouncingBall.y);
}
task main()
{
	Ball balls[10];
	int randx = random(30);
	int randy = random(30);
	int speedx = 1;
	int speedy = 1;
	for (int i = 0; i < 10; i++)
	{
		initBall(balls[i], 47+randx, 30+randy, 5, 5, speedx, speedy);
		randx = random(30);
		randy = random(30);
		speedx = speedx*-1;
		speedy = speedy*-1;
	}

	while (true)
	{
		eraseDisplay();
		for (int i = 0; i < 10; i++)
	{
		updateBall(balls[i]);
		drawball(balls[i]);
	}
		delay(17);
	}
}
