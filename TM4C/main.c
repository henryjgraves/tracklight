#include <stdint.h>
#include "hardware/memory.h"
#include "hardware/driver.h"
#include "hardware/LEDColors.h"

void FadeLED (volatile uint32_t* GPIO_PortFDataRegPtr, int value, int fade) {
    *GPIO_PortFDataRegPtr = value;
    Delay(fade);
}

int main (void) {
  volatile uint32_t* GPIO_PortFDataRegPtr = GetRegisterPtr(GPIO_PORTF_BASE_APB + 0x038U);
  volatile uint32_t* RCGCGPIO = GetRegisterPtr(GPIO_CLOCK_BASE + GPIO_CLOCK_OFFSET);

  // order matters here.
  InitializePortFClock();
  EnableGPIOPortClock(RCGCGPIO, GPIO_PORTF_CLOCK_BITMASK);
  EnablePortFLEDPins();

  int value = 0x00000000;
  while (GPIOPortClockEnabled(RCGCGPIO, GPIO_PORTF_CLOCK_BITMASK)) {
    FadeLED(GPIO_PortFDataRegPtr, value, 500);
    value = value + 0x00000001;
  }

  return 0;
}

