

int getRandomValue(int min, int max)
{
	int answer = random[max-min]+min;
	return answer;
}

task main()
{
	const int sizeOfNumbers = 7;
	int numbers[sizeOfNumbers];
	for (int i = 0; i < sizeOfNumbers; i++)
	{
		numbers[i] = i;
	}

	for (int i = 0; i < sizeOfNumbers; i++)
	{
		int index = getRandomValue(i,6);
		int temp = numbers[i];
		numbers[i] = numbers[index];
		numbers[index] = temp;
	}
	for (int i = 0; i < sizeOfNumbers; i++)
	{
		displayTextLine(i, "%i", numbers[i]);
	}
}
