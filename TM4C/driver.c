#include "hardware/driver.h"
#include "hardware/memory.h"

volatile uint32_t* GetRegisterPtr(uint32_t RegisterMemoryLocation) {
  return (volatile uint32_t *)(RegisterMemoryLocation);
}

void EnableGPIOPortClock(volatile uint32_t *RCGCGPIO, uint32_t PortClockBitMask) {
    *RCGCGPIO |= PortClockBitMask;
    (void)*RCGCGPIO;
}

int GPIOPortClockEnabled(volatile uint32_t* GPIO_ClockRegPtr, uint32_t PortClockBitMask) {
  if (*GPIO_ClockRegPtr & PortClockBitMask) {
    return 1;
  }

  return 0;
}

void Delay(int ms) {
  for (int i = 0; i < ms*1000; i++);
}

void InitializePortF() {
// get the gpio clock register.
  volatile uint32_t* RCGCGPIO = GetRegisterPtr(GPIO_CLOCK_BASE + GPIO_CLOCK_OFFSET);
  EnableGPIOPortClock(RCGCGPIO, GPIO_PORTF_CLOCK_BITMASK);
}

void EnablePortFLED() {
  if (GPIOPortClockEnabled(RCGCGPIO, GPIO_PORTF_CLOCK_BITMASK)) {
    PortFClockEnabled = 1;
    
    // Get port F register
    GPIO_PortFDataRegPtr = GetRegisterPtr(GPIO_PORTF_BASE_APB + 0x038U);

    // get direction and digital enabled registers
    volatile uint32_t* GPIO_PortFDirRegPtr = GetRegisterPtr(GPIO_PORTF_DIR);
    volatile uint32_t* GPIO_PortFDenRegPtr = GetRegisterPtr(GPIO_PORTF_DEN);

    // Set Pins 1-3 as output, enable pins as digital
    *GPIO_PortFDirRegPtr |= GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3;
    *GPIO_PortFDenRegPtr |= GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3;
  }
}


