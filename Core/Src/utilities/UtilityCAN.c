///////////////////////////////////////////////////////////////////////////////
//ARQUIVO:    UtilityCAN
//AUTOR:      Fábio Almeida
//CRIADO:     04/08/2023
//OBSERVAÇÕES:
////////////////////////////////////////////////////////////////////////////////
#include "main.h"
#include "global.h"
/*==============================================================================
CONSTANTES
==============================================================================*/
const uint32_t ECU_VLV_ADDRESS_PACK1 = 0x1BB81A01;
const uint32_t ECU_VLV_ADDRESS_PACK2 = 0x1BB81A02; //não utilizado aqui
const uint32_t ECU_VLV_ADDRESS_PACK3 = 0x1BB81A03;
const uint32_t MODULO_POTENCIA_ADD0 = 0x1E30FC90;
/*==============================================================================
RECEBE PACOTE CAN
==============================================================================*/
void recebePacoteCAN() {
	if(flagPacoteCAN) {
		flagPacoteCAN = false;

		if(canRxHeader.ExtId == MODULO_POTENCIA_ADD0) {
			flagLedCAN1 = true;
			contadorTimeoutModuloPotencia = TIMEOUT_REDE_CAN;
			//Nao há dados para serem tratados, apenas verifica a presença do módulo
		}
		//CAN MOTOR V3 não envia pacotes
	}
}
/*==============================================================================
ENVIA PACOTE CAN
==============================================================================*/
void enviaPacoteCAN() {
	static uint8_t pacote = 0;

	if(HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) != 3) {
		return; //Verifica se está livre
	}

	pacote ++;
	if(pacote > 2) {
		pacote = 1;
	}

	canTxHeader.RTR = CAN_RTR_DATA;
	canTxHeader.IDE = CAN_ID_EXT;
	canTxHeader.DLC = 8;
	canTxHeader.TransmitGlobalTime = DISABLE;

	if(pacote == 1) {
		canTxHeader.ExtId = ECU_VLV_ADDRESS_PACK1;

		canTxBuffer[0] = make8(velocidadeMotorHidraulico, 0);
		canTxBuffer[1] = make8(velocidadeMotorHidraulico, 1);

		canTxBuffer[2] = 0;
		canTxBuffer[3] = 0;

		canTxBuffer[4] = 0;
		canTxBuffer[5] = 0;

		canTxBuffer[6] = 0;
		canTxBuffer[7] = 0;

	}
	else if(pacote == 2) {
		canTxHeader.ExtId = ECU_VLV_ADDRESS_PACK3;
		canTxBuffer[0] = 0;
		canTxBuffer[1] = statusMotorHidraulico;
		canTxBuffer[2] = 0;
		canTxBuffer[3] = 0;
		canTxBuffer[4] = 0;
		canTxBuffer[5] = 0;
		canTxBuffer[6] = 0;
		canTxBuffer[7] = 0;
	}


	if(HAL_CAN_AddTxMessage(&hcan1, &canTxHeader, canTxBuffer, &canTxMailbox) != HAL_OK) {
	    Error_Handler();
	}

	/*
	while(HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) != 3) {
		//Aguarda fim da transmissão
	}*/
}
/*==============================================================================
FIM DO ARQUIVO
==============================================================================*/
