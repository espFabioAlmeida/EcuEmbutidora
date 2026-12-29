///////////////////////////////////////////////////////////////////////////////
//ARQUIVO:    UtilityUART
//AUTOR:      Fábio Almeida
//CRIADO:     03/01/2024
//OBSERVAÇÕES:
//USART3 - SENSOR ACIDEZ
//UART7 - IHM
//UART8 - DEBUGGER
////////////////////////////////////////////////////////////////////////////////
#include "main.h"
#include "global.h"
/*=============================================================================
SPRINTF IHM
==============================================================================*/
void sprintfIHM(uint32_t valor, uint8_t qntdDig) {
	//Enviar 0 em qntdDig para ignorar "zeros" a esquerda
	char dataChar[10];
	sprintf(dataChar, "%u", valor);

	switch(qntdDig) {
		case 9:
			if(valor < 100000000) {
				strcat(bufferEnviaIHM, "0");
			}
		case 8:
			if(valor < 10000000) {
				strcat(bufferEnviaIHM, "0");
			}
		case 7:
			if(valor < 1000000) {
				strcat(bufferEnviaIHM, "0");
			}
		case 6:
			if(valor < 100000) {
				strcat(bufferEnviaIHM, "0");
			}
		case 5:
			if(valor < 10000) {
				strcat(bufferEnviaIHM, "0");
			}
		case 4:
			if(valor < 1000) {
				strcat(bufferEnviaIHM, "0");
			}
		case 3:
			if(valor < 100) {
				strcat(bufferEnviaIHM, "0");
			}
		case 2:
			if(valor < 10) {
				strcat(bufferEnviaIHM, "0");
			}
	}

	strcat(bufferEnviaIHM, dataChar);
}
/*==============================================================================
APAGA BUFFER IHM
==============================================================================*/
void apagaBufferIHM() {
	memset(bufferIHM, 0x00, TAMANHO_BUFFER_IHM);
	HAL_UARTEx_ReceiveToIdle_DMA(&huart6, &bufferIHM, TAMANHO_BUFFER_IHM);
}
/*==============================================================================
APAGA BUFFER ENVIO IHM
==============================================================================*/
void apagaBufferEnvioIHM() {
	memset(bufferEnviaIHM, 0x00, TAMANHO_BUFFER_IHM);
}
/*==============================================================================
APAGA BUFFER PLMUG
==============================================================================*/
void apagaBufferPLMUG() {
	memset(bufferPLMUG, 0x00, TAMANHO_BUFFER_PLMUG);
	HAL_UARTEx_ReceiveToIdle_DMA(&huart1, &bufferPLMUG, TAMANHO_BUFFER_PLMUG);
}
/*==============================================================================
APAGA BUFFER ENVIO PLMUG
==============================================================================*/
void apagaBufferEnvioPLMUG() {
	memset(bufferEnviaPLMUG, 0x00, TAMANHO_BUFFER_PLMUG);
}
/*==============================================================================
APAGA BUFFER GNSS
==============================================================================*/
void apagaBufferGNSS() {
	memset(bufferGNSS, 0x00, TAMANHO_BUFFER_GNSS);
	HAL_UARTEx_ReceiveToIdle_DMA(&huart2, &bufferGNSS, TAMANHO_BUFFER_GNSS);
}
/*==============================================================================
REINICIA UART1
==============================================================================*/
HAL_StatusTypeDef reiniciarUART1() {
	HAL_StatusTypeDef status;

	// Interrompe somente a recepção, não a transmissão.
	status = HAL_UART_AbortReceive(&huart1);

	if(status != HAL_OK) {
		return status;
	}

	// Descarta qualquer pacote parcial.
	memset(bufferPLMUG, 0, sizeof(bufferPLMUG));

	// Limpa a flag IDLE pendente.
	__HAL_UART_CLEAR_IDLEFLAG(&huart1);

	// Inicia novamente a recepção DMA.
	status = HAL_UARTEx_ReceiveToIdle_DMA(&huart1, &bufferPLMUG, TAMANHO_BUFFER_PLMUG);

	if(status != HAL_OK) {
		return status;
	}

	// Reabilita a interrupção IDLE manual.
	__HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);

	return HAL_OK;
}
/*==============================================================================
REINICIA UART2
==============================================================================*/
HAL_StatusTypeDef reiniciarUART2() {
	HAL_StatusTypeDef status;

	// Interrompe somente a recepção, não a transmissão.
	status = HAL_UART_AbortReceive(&huart2);

	if(status != HAL_OK) {
		return status;
	}

	// Descarta qualquer pacote parcial.
	memset(bufferGNSS, 0, sizeof(bufferGNSS));

	// Limpa a flag IDLE pendente.
	__HAL_UART_CLEAR_IDLEFLAG(&huart2);

	// Inicia novamente a recepção DMA.
	status = HAL_UARTEx_ReceiveToIdle_DMA(&huart2, &bufferGNSS, TAMANHO_BUFFER_GNSS);

	if(status != HAL_OK) {
		return status;
	}

	// Reabilita a interrupção IDLE manual.
	__HAL_UART_ENABLE_IT(&huart2, UART_IT_IDLE);

	return HAL_OK;
}
/*==============================================================================
REINICIA UART6
==============================================================================*/
HAL_StatusTypeDef reiniciarUART6() {
	HAL_StatusTypeDef status;

	// Interrompe somente a recepção, não a transmissão.
	status = HAL_UART_AbortReceive(&huart6);

	if(status != HAL_OK) {
		return status;
	}

	// Descarta qualquer pacote parcial.
	memset(bufferIHM, 0, sizeof(bufferIHM));

	// Limpa a flag IDLE pendente.
	__HAL_UART_CLEAR_IDLEFLAG(&huart6);

	// Inicia novamente a recepção DMA.
	status = HAL_UARTEx_ReceiveToIdle_DMA(&huart6, &bufferIHM, TAMANHO_BUFFER_IHM);

	if(status != HAL_OK) {
		return status;
	}

	// Reabilita a interrupção IDLE manual.
	__HAL_UART_ENABLE_IT(&huart6, UART_IT_IDLE);

	return HAL_OK;
}
/*==============================================================================
FIM DO ARQUIVO
==============================================================================*/