#ifndef DRIVER_H
#define DRIVER_H

#include <stdint.h>

volatile uint32_t* GetRegisterPtr(uint32_t RegisterMemoryLocation);

void EnableGPIOPortClock(volatile uint32_t *RCGCGPIO, uint32_t PortClockBitMask);
int GPIOPortClockEnabled(volatile uint32_t* GPIORegPtr, uint32_t PortClockBitMask);

void Delay(int ms);

void InitializePortFClock();
void EnablePortFLED();

#endif // DRIVER_H