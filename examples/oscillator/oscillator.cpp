#include "daisy_seed.h"

using namespace daisy;

static DaisySeed hw;

static float render_osc() {
  static const float phs_inc = 440.f * (1.f / 48000.f);
  static float phs = 0.f;
  auto out = std::sin(phs * ((float)M_PI * 2.f));
  phs += phs_inc;
  if (phs > 1.f) {
    phs -= 1.f;
  }
  return out;
}

uint8_t DSY_SDRAM_BSS array[8];
uint32_t DSY_QSPI_BSS program[8];

static void AudioCallback(AudioHandle::InterleavingInputBuffer in,
                          AudioHandle::InterleavingOutputBuffer out,
                          size_t size) {
  for (size_t i = 0; i < size; i += 2) {
    out[i] = out[i + 1] = render_osc();
  }
}

int main(void) {
  hw.Init();

  for (int i = 0; i < 8; i++) {
    array[i] = i;
  }

  bool working = true;
  for (int i = 0; i < 8; i++) {
    if (array[i] != i)
      working = false;
  }

  if (program[0] != 0x20020000)
    working = false;

  // start callback
  hw.StartAudio(AudioCallback);

  bool ledstate = false;
  while (1) {

    if (working) {
      hw.SetLed(ledstate);
      ledstate = !ledstate;
      hw.DelayMs(250);
    }
  }
}
