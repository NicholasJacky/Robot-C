//paddle

//ball

//interaction functions


task main()
{
	Paddle playerPaddle;
	paddle oppenentPaddle;
	Ball pongBall;

	initPaddle(playerPaddle....);
	initPaddle(oppenentPaddle....);
	initBall(pongBall...);

	bool isRunning = true;
	bool isGameOver = false;

	const int maxScore = 5;

	while(isRunning)
	{
		//play pong
		while(isGameOver == false)
		{
			eraseDisplay();

			//updates

			moveBall(pongBall);
			moveOpenent(openentPaddle);
			movePlayer(playerPaddle);
			updateScore(pongBall,openentPaddle,playerPaddle);

			if(hasBallHitOpenent(pongBall,openentPaddle) == true)
			{
				//bounce ball to left
			}
			else if(hasBallHitPlayer(pongBall,playerPaddle) == true)
			{
				//bonce ball to right
			}


			if(playerPaddle.sore >= maxScore || oppenentPaddle.score >= maxScore)
			{
				isGameOver = true;
			}

			//draws
			displayScore(playerPaddle,oppenentPaddle);
			drawBall(pongBall);
			drawPaddle(playerPaddle);
			drawPaddle(oppenetPaddle);


			delay(17);
		}

		//handle game over stuff here.


	}



}
