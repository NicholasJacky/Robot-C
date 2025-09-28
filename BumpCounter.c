#pragma debuggerWindows("debugStream");
struct Button
{
	TNxtButtons selected;
	bool wasPressed;
};
void initButton(Button button, TNxtButtons selectedButton)
{
	button.selected = selectedButton;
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


task main()
{
	Button button;
	initButton(button,kEnterButton);
	int pressedCount = 0;
	while (true)
	{
		if (isBumped(button) == true)
		{
			pressedCount++;
			writeDebugStreamLine( "%i",pressedCount);
		}
	}
}
