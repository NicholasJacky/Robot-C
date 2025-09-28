struct Ball
{
	int x;
	int y;
	int width;
	int height;
	int xSpeed;
	int ySpeed;
}
struct Paddle
{
	int x;
	int y;
	int width;
	int height;
	int ySpeed;
	int Score;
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
void initPaddle(Paddle paddle, int x, int y, int width, int height, int ySpeed, int score)
{
	paddle.x = x;
	paddle.y = y;
	paddle.width = width;
	paddle.height = height;
	paddle.ySpeed = ySpeed;
	paddle.score = score;
}
void drawPaddle(Paddle paddle)
{
	drawRect(paddle.x, paddle.y, paddle.x+paddle.width, paddle.y+paddle.height);
}
void drawball(Ball bouncingBall)
{
	drawEllipse(bouncingBall.x,bouncingBall.y,bouncingBall.width+bouncingBall.x,bouncingBall.height+bouncingBall.y);
}
void hasLeftPaddleHit(Ball ball, Paddle player1)
{
	if (ball.x <= player1.x + player1.width && ball.y <= player1.y + player1.height && ball.y+ball.height >= player1.y)
	{
		ball.xSpeed = abs(ball.xSpeed);
	}
}
void hasRightPaddleHit(Ball ball,Paddle player2)
{
	if (ball.x + ball.width >= player2.x && ball.y <= player2.y + player2.height && ball.y+ball.height >= player2.y)
	{
		ball.xSpeed = -abs(ball.xSpeed);
	}

}
void updateBall(Ball ball, Paddle player1, Paddle player2)
{
	ball.x = ball.x+ball.xSpeed;
	ball.y = ball.y+ball.ySpeed;
	if (ball.y <= 0)
	{
		ball.ySpeed = ball.ySpeed*-1;
	}
	else if (ball.y+ball.height >= 63 )
	{
		ball.ySpeed = ball.ySpeed*-1;
	}
	// double check if this is necessary.
	else if (ball.x <= 0)
	{
		ball.xSpeed = ball.xSpeed*-1;
		player2.Score ++;
		//delay(500);
		ball.x = 47;
		ball.y = 32;
	}
	else if (ball.x+ball.width >= 99)
	{
		ball.xSpeed = ball.xSpeed*-1;
		player1.Score ++;
		//delay(500);
		ball.x = 47;
		ball.y = 32;
	}
}
//==========================================================================================================================
void movePaddlePlayer(Paddle player1)
{
	if (nNxtButtonPressed == kEnterButton && player1.y+player1.height <= 63)
	{
		player1.y += player1.ySpeed;
	}
	else if (nNxtButtonPressed == kExitButton && player1.y >= 0)
	{
		player1.y -= player1.ySpeed;
	}
}
//=============================================================================================================================
void movePaddleOponnent(Paddle player2, Ball bouncingBall)
{

	if (bouncingBall.ySpeed == 1 && player2.y+player2.height <= 63)
	{

		player2.y += player2.ySpeed;
	}
	else if (bouncingBall.ySpeed == -1 && player2.y >= 0)
	{
		player2.y -= player2.ySpeed;
	}
}
task main()
{
	bool player1WIN = false;
	bool player2WIN = false;
	bool more = true;
	time1[T1] = 0;
	Paddle player1;
	initPaddle(player1, 0, 15, 4, 17, 1, 0);
	Paddle player2;
	initPaddle(player2, 95, 15, 4, 19,1, 0);//CHANGE THE VALUES
	Ball bouncingBall;
	initBall(bouncingBall, 47, 30, 5, 5, 1, 1);

	while (more)
	{
		if (player1WIN == false && player2WIN == false)
		{
			eraseDisplay();
			hasLeftPaddleHit(bouncingBall, player1);
			hasRightPaddleHit(bouncingBall, player2);
			movePaddlePlayer(player1);
			updateBall(bouncingBall, player1, player2);

			displayCenteredTextLine(0,"%i	|	%i", player1.Score, player2.Score);
			drawball(bouncingBall);
			drawPaddle(player1);
			drawPaddle(player2);
			if (time1[T1] >= (signed)random[200])
			{
				movePaddleOponnent(player2, bouncingBall);
				time1[T1] = 0;
			}
			delay(17);
			if (player1.Score == 5)
			{
				player1WIN = true;
			}
			if (player2.Score == 5)
			{
				player2WIN = true;
			}
		}
		eraseDisplay();
		if (player1WIN)
		{
			while(nNxtButtonPressed != kRightButton)
			{
				displayCenteredBigTextLine(2,"YOU WIN");
				displayCenteredTextLine(4,"left to exit");
				displayCenteredTextLine(5,"right to continue");
			}
			while(nNxtButtonPressed == kRightButton)
			{
				player1WIN = false;
				player2WIN = false;
				player1.Score = 0;
				player2.Score = 0;
			}
		}
		if (player2WIN)
		{
			while(nNxtButtonPressed != kRightButton)
			{
				displayCenteredBigTextLine(2,"YOU WIN");
				displayCenteredTextLine(4,"left to exit");
				displayCenteredTextLine(5,"right to continue");
			}
			while(nNxtButtonPressed == kRightButton)
			{
				player1WIN = false;
				player2WIN = false;
				player1.Score = 0;
				player2.Score = 0;
			}
		}
	}
}
