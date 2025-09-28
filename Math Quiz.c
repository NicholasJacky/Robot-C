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
	float numberBeforeOperation;
	float numberAfterOperation;
	Operations op;
	float answers[MAXIMUM_ANSWERS];
	int correctAnswerIndex;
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
	float decimal = question.correctAnswer - (float)correctAnswerWithoutDecimal;
	int decimalAnswer = decimal * 100.00;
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
		float intToDecimal = (float)randomAnswersOffsetCalculationsDecimal[i]/100.0;
		question.answers[i] = (float)intToDecimal + question.answers[i];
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
	writeDebugStreamLine("%i", randomCorrectAnswerPlacement);
	question.correctAnswerIndex = randomCorrectAnswerPlacement;
}

void updateSelector(Selector selector, Button up, Button down)
{
	if (selector.y+selector.height >= 17 && isBumped(down))
	{
		selector.index ++;
		selector.y -= 8;
	}
	if ( selector.y <= 27 && isBumped(up))
	{
		selector.index --;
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
	char symbols[] = {'+','-','*','/'};
	displayTextLine(1, "%i %c %i", question.numberBeforeOperation, symbols[(int)question.op], question.numberAfterOperation);
	drawAnswers(question);
}

bool isAnswerSelectedCorrect(Selector selector, Question question)
{
	if (selector.index == question.correctAnswerIndex)
	{
		writeDebugStreamLine( "correctAnswerIndex: %f",	question.correctAnswerIndex);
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
	initSelector(selector, 47, 32, 6, 6);

	Question questions[questionAmmount];

	while(true)
	{
		float amountCorrect = 0;
		int amountWrong = 0;

		for(int i = 0; i < questionAmmount; i++)
		{
			initQuestions(questions[i],3);
		}
		for(int i = 0; i < questionAmmount;)
		{
			eraseDisplay();
			updateSelector(selector, up, down);
			drawQuestion(questions[i]);
			drawAnswers(questions[i]);
			drawASelector(selector);
			if (isBumped(selectButton))
			{
				if (isAnswerSelectedCorrect(selector, questions[i]))
				{
				amountCorrect++;
				i++;
				}
				else
				{
				amountWrong++;
				i++;
				}
			}
			delay(16);
		}
		eraseDisplay();
		for(int i = 0; i < 1;)
		{
			displayTextLine(1, "%i right", amountCorrect);
			displayTextLine(2, "%i wrong", amountWrong);
			displayTextLine(4, "%0.2f percent", (amountCorrect/questionAmmount) * 100);
			displayTextLine(6,"down to exit");
			displayTextLine(7,"up to continue");
			if (isBumped(up))
			{
				i++;
			}
			if (isBumped(down))
			{
				while(true)
				{
					eraseDisplay();
				}
			}
		}
	}
}
