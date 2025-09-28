

void PlayPuppySniffSound()
{
	playSoundFile("PuppySniff.rso");
	while(bSoundActive)
	{
	}
}

task main()
{
	PlayPuppySniffSound();
}
