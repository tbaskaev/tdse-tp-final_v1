#include "main.h"
#include "hm10.h"
#include <string.h>

/* macros */

/* external variables */

/* internal variables */

/* internal functions */

/* interface */
void HM10_Init(HM10_handle_t *handle, UART_HandleTypeDef *huart, GPIO_TypeDef *cs_port, uint16_t cs_pin, GPIO_PinState cs_signal_active)
{
	handle->error = false;
	handle->huart = huart;
	handle->receive_complete = false;
	handle->transmit_complete = false;
	handle->cs_gpio_port = cs_port;
	handle->cs_pin = cs_pin;
	handle->cs_signal_active = cs_signal_active;
}

HM10_response_t HM10_SendData(HM10_handle_t *handle, char *tx_buf)
{
	handle->transmit_complete = false;
	handle->error             = false;

	memcpy( handle->tx_buf, tx_buf, HM10_BUFFER_LEN_TX);
	if ( HAL_UART_Transmit_IT( handle->huart, (uint8_t*)handle->tx_buf, HM10_BUFFER_LEN_TX) != HAL_OK ) {
		return HM10_ERROR;
	}
	return HM10_OK;
}


void HM10_Abort(HM10_handle_t *handle) {
	HAL_UART_Abort_IT(handle->huart);
}

/* Callbacks */
void HM10_TxCpltCallback(UART_HandleTypeDef *huart, HM10_handle_t *handle) {
	if ( huart == handle->huart) {
		handle->transmit_complete = true;
	}
}

void HM10_RxCpltCallback(UART_HandleTypeDef *huart, HM10_handle_t *handle) {
    if ( huart == handle->huart ) { // is called when receive one byte (?)
    	handle->receive_complete = true;
    	// TODO: see this:
    	// HAL_UART_Receive_IT() // rearmar la interrupcion para recibir el siguiente byte
    }
}

void HM10_ErrorCallback(UART_HandleTypeDef *huart, HM10_handle_t *handle) {
	if ( huart == handle->huart ) {
		handle->error = true;
	}
}
