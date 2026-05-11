#include "daisy_seed.h"

using namespace daisy;

DaisySeed hardware;

void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out,
                   size_t size) {
  for (size_t i = 0; i < size; i++) {
    out[0][i] = in[0][i];
    out[1][i] = in[1][i];
  }
}

int main(void) {
  hardware.Init();
  bool led_state = true;

  for (;;) {
    hardware.SetLed(led_state);
    led_state = !led_state;
    hardware.DelayMs(500);
  }
}
