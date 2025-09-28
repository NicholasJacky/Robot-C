#pragma debuggerWindows("nxtLCDScreen")
#pragma debuggerWindows("debugStream")
#define MAXIMUM_ANSWERS 4
#define STARTING_NUMBER 0
#define MAX_NUMBER_GENERATED 5
#define OFFSET 10
#define questionAmmount 10
struct Button
{
	TNxtButtons selected;
	bool wasPressed;
};
enum Operations
{
	Add, Subtract, Multiply, Divide
};

void initButton(Button button, TNxtButtons selectedButton)
{
	button.selected = selectedButton;
	button.wasPressed = false;
}

bool isBumped(Button button)
{
	if (nNxtButtonPressed == button.selected)
	{
		button.wasPressed = true;
	}
	else if (button.wasPressed)
	{
		button.wasPressed = false;
		return true;
	}
	return false;
}

struct Selector
{
	int x;
	int y;
	int width;
	int height;
	int index;
}

struct Question
{
	int y;
	float correctAnswer;
	int numberBeforeOperation;
	int numberAfterOperation;
	Operations op;
	float answers[MAXIMUM_ANSWERS];
}

void initSelector(Selector selector, int x, int y, int width, int height)
{
	selector.x = x;
	selector.y = y;
	selector.width = width;
	selector.height = height;
	selector.index = 0;
}

void solve(Question question)
{
	switch(question.op)
	{
		case Add:
			question.correctAnswer = question.numberBeforeOperation + question.numberAfterOperation;
			break;
		case Subtract:
			question.correctAnswer = question.numberBeforeOperation - question.numberAfterOperation;
			break;
		case Multiply:
			question.correctAnswer = question.numberBeforeOperation * question.numberAfterOperation;
			break;
		case Divide:
			if (question.numberAfterOperation == 0)
			{
				question.numberAfterOperation = 1;
			}
			question.correctAnswer = question.numberBeforeOperation / question.numberAfterOperation;
			break;
	}
}
//-------------------------------------------------------------------------------------------------------------------------------
float getRandomValue(int min, int max)
{
	int answer = random[max-min]+min;
	return answer;
}

void getRandomDecimal(Question question)
{
	int randomAnswersOffsetCalculationsDecimal[OFFSET*2];
	int correctAnswerWithoutDecimal = question.correctAnswer;
	float decimal = question.correctAnswer - correctAnswerWithoutDecimal;
	int decimalAnswer = decimal * 100;
	int startingIncorrectAnswerDecimal = decimalAnswer - OFFSET;
	for (int i = 0; i < OFFSET*2;)
	{
		if (startingIncorrectAnswerDecimal != decimalAnswer)
		{
			randomAnswersOffsetCalculationsDecimal[i] = startingIncorrectAnswerDecimal;
			i++;
			startingIncorrectAnswerDecimal++;
		}
		else
		{
			startingIncorrectAnswerDecimal++;
		}
	}
	for (int i = 0; i < OFFSET*2-1; i++)
	{
		int index = getRandomValue(i,OFFSET*2-1);
		float temp = randomAnswersOffsetCalculationsDecimal[i];
		randomAnswersOffsetCalculationsDecimal[i] = randomAnswersOffsetCalculationsDecimal[index];
		randomAnswersOffsetCalculationsDecimal[index] = temp;
	}
	for (int i = 0; i < MAXIMUM_ANSWERS; i++)
	{
		float intToDecimal = randomAnswersOffsetCalculationsDecimal[i]/100.0;
		question.answers[i] = intToDecimal + question.answers[i];
	}
	for (int i = 0; i < MAXIMUM_ANSWERS; i++)
	{
	}
}

void getRandomAnswers(Question question)
{
	char symbols[] = {'+','-','*','/'};
	const int SizeOfOffsetMinusCorrect= OFFSET*2-1;
	int randomAnswersOffsetCalculations[SizeOfOffsetMinusCorrect];
	float startingIncorrectAnswer = question.correctAnswer - OFFSET;
	for (int i = 0; i < SizeOfOffsetMinusCorrect;)
	{
		if (startingIncorrectAnswer != question.correctAnswer)
		{
			randomAnswersOffsetCalculations[i] = startingIncorrectAnswer;
			i++;
		}
		startingIncorrectAnswer++;
	}
	for (int i = 0; i < SizeOfOffsetMinusCorrect; i++)
	{
		int index = getRandomValue(i,SizeOfOffsetMinusCorrect-1);
		float temp = randomAnswersOffsetCalculations[i];
		randomAnswersOffsetCalculations[i] = randomAnswersOffsetCalculations[index];
		randomAnswersOffsetCalculations[index] = temp;
	}
	for (int i = 0; i < MAXIMUM_ANSWERS; i++)
	{
		question.answers[i] = randomAnswersOffsetCalculations[i];
	}
}

void initQuestions(Question question, int y)
{
	question.y = y;
	question.numberBeforeOperation = random[MAX_NUMBER_GENERATED];
	question.numberAfterOperation = random[MAX_NUMBER_GENERATED];
	question.op = (Operations)random[3];
	solve(question);
	getRandomAnswers(question);
	if (question.op == Divide)
	{
		getRandomDecimal(question);
	}
	int randomCorrectAnswerPlacement = random[MAXIMUM_ANSWERS-1];
	question.answers[randomCorrectAnswerPlacement] = question.correctAnswer;
}

void updateSelector(Selector selector, Button up, Button down)
{
	if (selector.y+selector.height >= 17 && isBumped(down))
	{
		selector.index --;
		selector.y -= 8;
	}
	if ( selector.y <= 27 && isBumped(up))
	{
		selector.index ++;
		selector.y += 8;
	}
}

void drawASelector(Selector selector)
{
	drawEllipse(selector.x,selector.y,selector.width+selector.x,selector.height+selector.y);
}

void drawAnswers(Question question)
{
	char letters[] = {'A','B','C','D'};
	for (int i = 0; i < MAXIMUM_ANSWERS; i++)
	{
		if (question.op != Divide)
		{
			displayTextLine(3+i, "%c %i", letters[i], question.answers[i]);
		}
		else
		{
			displayTextLine(3+i, "%c %.2f", letters[i], question.answers[i]);
		}
	}
}

void drawQuestion(Question question)
{
	writeDebugStreamLine( "question.op: %i",	question.op);
	char symbols[] = {'+','-','*','/'};
	displayTextLine(1, "%i %c %i", question.numberBeforeOperation, symbols[(int)question.op], question.numberAfterOperation);
	drawAnswers(question);
}

bool isAnswerSelectedCorrect(Button selectButton, Selector selector, Question question)
{
	//writeDebugStreamLine( "selector.index: %f",	selector.index);
	//writeDebugStreamLine( "question.op: %i",	question.op);
	// COMPARE THE SELECTED ANSWER TO THE ANSWERS ARRAY
	if (!isBumped(selectButton))
	{
		return false;
	}
	if (selector.index == question.correctAnswer)
	{
		return true;
	}
	return false;
}

task main()
{
	clearDebugStream();
	Button up;
	initButton(up,kEnterButton);

	Button down;
	initButton(down,kExitButton);

	Button selectButton;
	initButton(selectButton,kRightButton);

	Selector selector;
	initSelector(selector, 47, 9, 6, 6);

	Question questions[questionAmmount];
	for(int i = 0; i < questionAmmount; i++)
	{
		initQuestions(questions[i],3);
	}
	int amountCorrect = 0;
	int amountWrong = 0;

	while(true)
	{
		for(int i = 0; i < questionAmmount;)
		{
			eraseDisplay();
			updateSelector(selector, up, down);
			drawQuestion(questions[i]);
			drawAnswers(questions[i]);
			drawASelector(selector);
				if (isAnswerSelectedCorrect(selectButton, selector, questions[i]))
			{
				amountCorrect++;
				i++;
			}
			else if ()// SOmething aHas To be HereE and it cant be is answer selectededededededededede
			{
				amountWrong++;
				i++;
			}
			delay(16);
		}
	}
	//for(int i = 0; i < 1;)
	//	{
	//		if (isBumped(up))
	//		i++;
	//	}
	//	if (isBumped(down))
	//	{
	//		while(1)
	//		{}
	//	}
}
