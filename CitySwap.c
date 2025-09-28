// 4 buildings and they will be lined up from smallest to largest, there will be a selector and you can use it to swap the buildings.
// Use fill Rect to highlight the seleted building.

#define MAXIMUM_BUILDINGS 4
#define STARTING_NUMBER 0
struct Button
{
	TNxtButtons selected;
	bool wasPressed;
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

struct Building
{
	int x;
	int y;
	int width;
	int height;
	bool isFilled;
}

void initBuildings(Building building, int x, int y, int width, int height)
{
	building.x = x;
	building.y = y;
	building.width = width;
	building.height = height;
	building.isFilled;
}

void initSelector(Selector selector, int x, int y, int width, int height)
{
	selector.x = x;
	selector.y = y;
	selector.width = width;
	selector.height = height;
	selector.index = 0;
}

void drawBuilding(Building building)
{
	drawRect(building.x,building.y,building.width+building.x,building.height+building.y);
	if (building.isFilled)
	{
		fillRect(building.x,building.y,building.width+building.x,building.height+building.y);
	}
}

void drawASelector(Selector selector)
{
	drawEllipse(selector.x,selector.y,selector.width+selector.x,selector.height+selector.y);
}


task main()
{
	Button leftButton;
	Button rightButton;
	Button selectButton;
	Selector selector;
	initButton(selectButton,kEnterButton);
	initButton(leftButton,kLeftButton);
	initButton(rightButton,kRightButton);
	Building buildings[MAXIMUM_BUILDINGS];
	initSelector(selector, 5, 53, 10, 10);
	for (int i = 0; i < MAXIMUM_BUILDINGS;i++)
	{
		initBuildings(buildings[i], 2 + i*25, 0, 20, i*14 + 10);
		buildings[i].isFilled = false;
	}
	for (int i = 0; i < MAXIMUM_BUILDINGS;i++)
	{
		drawBuilding(buildings[i]);
	}

	int selectedIndex1 = STARTING_NUMBER;
	int selectedIndex2 = STARTING_NUMBER;
	int numberCount = 0;
	while (true)
	{
		eraseDisplay();

		if (selector.x >= 20 && isBumped(leftButton))
		{
			selector.index --;
			selector.x = selector.x - 25;
		}
		if (selector.x+selector.width <= 80 && isBumped(rightButton))
		{
			selector.index ++;
			selector.x = selector.x + 25;
		}
		if (isBumped(selectButton))
		{
			numberCount ++;
			clearDebugStream();
			writeDebugStreamLine( "numberCount: %i index: %i ",numberCount, selector.index);
			buildings[selector.index].isFilled = true;
			if (numberCount == 1)
			{
				selectedIndex1 = selector.index;
			}
			else if (numberCount == 2)
			{
				selectedIndex2 = selector.index;
			}

		}

		if (numberCount == 2)
		{
			buildings[selectedIndex1].isFilled = false;
			buildings[selectedIndex2].isFilled = false;

			writeDebugStreamLine( "Swap ");
			writeDebugStreamLine( "numberCount: %i index: %i ",numberCount, selector.index);
			writeDebugStreamLine( "selectedIndex2: %i selectedIndex1: %i ",selectedIndex1, selectedIndex2);
			writeDebugStreamLine( "Height of selectedIndex1 %i Height of selectedIndex2%i", buildings[selectedIndex1].height, buildings[selectedIndex2].height);
			int tempXVaue = buildings[selectedIndex1].height;
			buildings[selectedIndex1].height = buildings[selectedIndex2].height;
			buildings[selectedIndex2].height = tempXVaue;
			numberCount = 0;
		}

		drawASelector(selector);
		for (int i = 0; i < MAXIMUM_BUILDINGS;i++)
		{
			drawBuilding(buildings[i]);
		}

		delay(17);
	}
}
