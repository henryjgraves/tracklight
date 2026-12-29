#include <stdint.h>
#include "hardware/memory.h"
#include "hardware/driver.h"
#include "hardware/LEDColors.h"

void InitLED () { 
  InitializePortF();
  EnableGPIOPortClock(RCGCGPIO, GPIO_PORTF_CLOCK_BITMASK);
  EnablePortFLED();
}


int main (void) {
  InitLED();

  volatile uint32_t* GPIO_PortFDataRegPtr = GetRegisterPtr(GPIO_PORTF_BASE_APB + 0x038U);

  while (GPIOPortClockEnabled(RCGCGPIO, GPIO_PORTF_CLOCK_BITMASK)) {
    *GPIO_PortFDataRegPtr = 0x06;
    Delay(200);
    *GPIO_PortFDataRegPtr = 0x00;
    Delay(200);
  }

  return 0;
}

