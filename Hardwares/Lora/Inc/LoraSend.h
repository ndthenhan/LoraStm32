#ifndef LORASEND_H
#define LORASEND_H

#include "main.h"

void LoRa_SendCommand(char *cmd, char *responseBuffer, uint32_t bufferSize, volatile uint8_t *commandCompleteFlag);

#endif // LORASEND_H
