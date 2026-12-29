/*
 * global.h
 *
 *  Created on: Aug 23, 2023
 *      Author: User
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#define VERSAO_FIRMWARE 1
#define SUBVERSAO_FIRMWARE 0

#include <stdint.h>

enum BOOL {
	false,
	true
};

#define TAMANHO_BUFFER_IHM 				256
#define TAMANHO_BUFFER_PLMUG			32
#define TAMANHO_BUFFER_GNSS				1024

#define MINIMO_VELOCIDADE_MOTOR			100

#define TIMEOUT_REDE_CAN				10
#define TIMEOUT_PLMUG					30
#define TIMEOUT_GNSS					15


enum COMANDO_ENCHIMENTO {
	ENCHIMENTO_SEM_ALTERACAO,
	ENCHIMENTO_INICIAR,
	ENCHIMENTO_FINALZIAR,

	ERRO_COMANDO_ENCHIMENTO
};

enum COMANDO_MOTOR_ROSCA {
	MOTOR_ROSCA_DESLIGAR,
	MOTOR_ROSCA_LIGAR,

	ERRO_COMANDO_MOTOR_ROSCA
};

enum COMANDO_MOTOR_HIDRAULICO {
	MOTOR_HIDRAULICO_AUTOMATICO,
	MOTOR_HIDRAULICO_PARAR,
	MOTOR_HIDRAULICO_AVANCAR,
	MOTOR_HIDRAULICO_RECUAR,

	ERRO_COMANDO_MOTOR_HIDRAULICO
};

enum STATUS_ENCHIMENTO {
	ENCHIMENTO_EM_CURSO = 1,
	ENCHIMENTO_STAND_BY
};

enum STATUS_SENSOR_ROSCA {
	SENSOR_ROSCA_SEM_MATERIAL,
	SENSOR_ROSCA_COM_MATERIAL
};

enum STATUS_MOTOR_HIDRAULICO {
	MOTOR_HIDRAULICO_PARADO,
	MOTOR_HIDRAULICO_AVANCANDO,
	MOTOR_HIDRAULICO_RECUANDO
};

enum SATUS_GNSS {
	GNSS_OK,
	GNSS_SEM_POSICAO,
	GNSS_FALHA
};

enum SEMENTES_PLMUG {
	SOJA,
	AVEIA_BRANCA,
	AVEIA_PRETA,
	TRIGO,
	MILHO,
	FEIJAO,
	ARROZ,
	MILHETO,
	AZEVEM,
	SORGO,

	ERRO_SEMENTES_PLMUG
};

typedef struct {
	uint16_t latitudeInteiro;
	uint32_t latitudeDecimal;
	uint8_t	 isNorte;
	uint16_t longitudeInteiro;
	uint32_t longitudeDecimal;
	uint8_t	 isLeste;
} PosicaoGPSGoogleMapsTypedef;

typedef struct {
  uint16_t latitudeGraus;
  uint16_t latitudeMinutos;
  uint32_t latitudeSegundos;
  uint16_t longitudeGraus;
  uint16_t longitudeMinutos;
  uint32_t longitudeSegundos;
  char hemisferio; //N ou  S
  char indicadorWE; //W ou E
} CoordenadasTypeDef;

typedef struct {
	uint8_t hora;
	uint8_t minuto;
	uint8_t segundo;
	uint8_t dia;
	uint8_t mes;
	uint8_t ano;
} DataHoraGNSSTypeDef;

extern CAN_HandleTypeDef hcan1;
extern I2C_HandleTypeDef hi2c1;
extern RTC_HandleTypeDef hrtc;
extern UART_HandleTypeDef huart8;
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart6;

extern CAN_TxHeaderTypeDef	canTxHeader;
extern CAN_RxHeaderTypeDef	canRxHeader;

extern PosicaoGPSGoogleMapsTypedef
	posicaoAtualGoogleMaps;

extern CoordenadasTypeDef
	posicaoAtualGNSS;

extern DataHoraGNSSTypeDef
	dataHoraAtualGNSS;

extern RTC_DateTypeDef sDate;
extern RTC_TimeTypeDef sTime;

extern uint8_t
	flagPacoteCAN,
	flagEnviaPacoteCAN,
	flagPacoteIHM,
	flagPacoteGNSS,
	flagPacotePLMUG,
	flagEnviaPacotePLMUG,
	flagLedCAN1,
	flagLedIHM,
	flagLedPLMUG,

	flagEnchimento,
	flagMotorRosca,

	flagEmergencia,
	flagEmergencia1,
	flagEmergencia2,
	flagMembrana1,
	flagMembrana2,
	flagFalhaModuloPotencia,
	flagFalhaMotorCAN,
	flagFalhaPLMUG;

extern uint8_t
	comandoMotorHidraulico,

	statusSensorRosca,
	statusMotorHidraulico,
	statusGNSS,

	tipoSementePLMUG,

	contadorTimeoutModuloPotencia,
	contadorTimeoutPLMUG,
	contadorTimeoutGNSS,

	tamanhoPacoteRecebidoPLMUG,

	crcMsb,
	crcLsb;

extern uint16_t
	temperatura,
	umidade,

	velocidadeMotorHidraulicoPercentual,
	velocidadeMotorHidraulico;

extern uint32_t
	canTxMailbox,
	materialPorMinuto,
 	materialPorSegundo,
	totalizadorMaterial,
	totalizadorMaterialGramas;

extern uint8_t
	canTxBuffer[8],
	canRxBuffer[8];

extern char
	bufferIHM[TAMANHO_BUFFER_IHM],
	bufferEnviaIHM[TAMANHO_BUFFER_IHM],

	bufferGNSS[TAMANHO_BUFFER_GNSS],

	bufferPLMUG[TAMANHO_BUFFER_PLMUG],
	bufferEnviaPLMUG[TAMANHO_BUFFER_PLMUG];

#endif /* INC_GLOBAL_H_ */
