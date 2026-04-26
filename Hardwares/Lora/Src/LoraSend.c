#include "LoraSend.h"
#include <string.h>
#include "printITM.h"
#include "usart.h"

void LoRa_SendCommand(char *cmd, char *responseBuffer, uint32_t bufferSize, volatile uint8_t *commandCompleteFlag) {
    // 1. Clear the flag and buffer before sending
    *commandCompleteFlag = 0;
    memset(responseBuffer, 0, bufferSize);

    // 2. Send the command
    HAL_UART_Transmit(&huart2, (uint8_t*)cmd, strlen(cmd), 1000);
    printITMport(0, "Sent: %s", cmd); // Debug log

    // 3. Wait for the interrupt to set command_finished
    // We add a timeout (5 seconds) so it doesn't hang forever
    uint32_t startTime = HAL_GetTick();
    while (!(*commandCompleteFlag)) {
        if ((HAL_GetTick() - startTime) > 5000) {
            printITMport(0, "Error: Timeout waiting for response\n");
            return;
        }
    }

    // 4. Print what the LoRa module said back
    printITMport(0, "LoRa Response: %s\n", responseBuffer);
}
