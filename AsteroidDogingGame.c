
struct Ball
{
	int x;
	int y;
	int width;
	int height;
	int xSpeed;
	int ySpeed;
}
struct Triangle
{
	int x;
	int y;
	int width;
	int height;
	int xSpeed;
	int Score;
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
void updateTriangle(Triangle triangle)
{
	if (triangle.x >= 0 && nNxtButtonPressed == kLeftButton)
	{
		triangle.x--;
	}
	else if (triangle.x+triangle.width <= 99 && nNxtButtonPressed == kRightButton)
	{
		triangle.x++;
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
void initTriangle(Triangle spaceShip, int x, int y, int width, int height, int xSpeed, int score)
{
	spaceShip.x = x;
	spaceShip.y = y;
	spaceShip.width = width;
	spaceShip.height = height;
	spaceShip.xSpeed = xSpeed;
	spaceShip.Score = score;
}
void drawball(Ball bouncingBall)
{
	drawEllipse(bouncingBall.x,bouncingBall.y,bouncingBall.width+bouncingBall.x,bouncingBall.height+bouncingBall.y);
}
void drawTriangle(Triangle spaceShip)
{
	drawLine(spaceShip.x,spaceShip.y, spaceShip.x + spaceShip.width, spaceShip.y);
	drawLine(spaceShip.x, spaceShip.y, spaceShip.x + (spaceShip.width/2), spaceShip.y + spaceShip.height);
	drawLine(spaceShip.x + (spaceShip.width/2), spaceShip.y + spaceShip.height, spaceShip.x + spaceShip.width, spaceShip.y);
}
task main()
{
	while (true)
	{
	bool more = true;
	float score = time1[T1];
	Ball balls[10];
	Triangle ship;
	int randx = random(40);
	int randy = random(40);
	int speedx = 1;
	int speedy = 1;
	int lives = 10;
	initTriangle(ship, 45, 1, 5, 5, 1, 0);
	for (int i = 0; i < 10; i++)
	{
		initBall(balls[i], 47+randx, 30+randy, 3, 3, speedx, speedy);
		randx = random(30);
		randy = random(30);
		speedx = speedx*-1;
		speedy = speedy*-1;
	}
	time1[T1] = 0;
	while (more)
	{
		score = time1[T1];
		randx = random(30);
		randy = random(30);
		eraseDisplay();
		for (int i = 0; i < 10; i++)
		{
			updateBall(balls[i]);
			drawball(balls[i]);
		}
		updateTriangle(ship);
		drawTriangle(ship);
		displayTextLine(0, "%i", lives);
		for (int i = 0; i < 10; i++)
		{
			if (ship.y+ship.height >= balls[i].y && (ship.x <= balls[i].x && ship.x + ship.width >= balls[i].x + balls[i].width))
			{
				balls[i].x = randx;
				balls[i].y = randy;
				lives --;
			}
		}
		if (lives <= 0)
		{
			more = false;
		}
		delay(20);
	}
	eraseDisplay();
	while(nNxtButtonPressed != kRightButton)
			{
				displayTextLine(0, "%0.2f Second(s)", score/1000);
				displayCenteredBigTextLine(2, "GAME");
				displayCenteredBigTextLine(4, "OVER");
				displayCenteredTextLine(6,"left to exit");
				displayCenteredTextLine(7,"right to continue");
			}
			while(nNxtButtonPressed == kRightButton)
			{
				more = true;
				lives = 10;
			}
}
}
