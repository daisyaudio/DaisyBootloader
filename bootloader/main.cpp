#include "bootloader.h"
#include "fatloader.h"
#include "daisy_seed.h"

using namespace daisy;

DaisySeed hw;
Bootloader boot;

void AudioCallback(AudioHandle::InputBuffer  in,
				   AudioHandle::OutputBuffer out,
				   size_t                    size)
{
	for (size_t i = 0; i < size; i++)
	{
		out[0][i] = out[1][i] = 0;
	}

	boot.AudioProcess(in, out, size);
}

int main(void)
{
	hw.Configure();
	hw.Init(true);

	SCB_DisableDCache();

	boot.Init(hw);

	hw.StartAudio(AudioCallback);

	while(1) 
	{
		boot.LoopProcess();
	}
}
