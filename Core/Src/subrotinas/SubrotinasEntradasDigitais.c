///////////////////////////////////////////////////////////////////////////////
//ARQUIVO:    SubrotinasEntradasDigitais.c
//AUTOR:      Fábio Almeida
//CRIADO:     29/12/2026
//OBSERVAÇÕES:
////////////////////////////////////////////////////////////////////////////////
#include "main.h"
#include "global.h"
/*==============================================================================
CONSTANTES
==============================================================================*/
/*==============================================================================
LEITURA ENTRADAS DIGITAIS
==============================================================================*/
void leituraEntradasDigitais() {
    
    if(statusSensorRosca == SENSOR_ROSCA_COM_MATERIAL) {
        if(debounce(IN3_GPIO_Port, IN3_Pin)) {
            statusSensorRosca = SENSOR_ROSCA_SEM_MATERIAL;
        }
    }
    else {
        if(debounceInverso(IN3_GPIO_Port, IN3_Pin)) {
            statusSensorRosca = SENSOR_ROSCA_COM_MATERIAL;
        }
    }

    if(flagEmergencia1) {
        if(debounce(IN4_GPIO_Port, IN4_Pin)) {
            flagEmergencia1 = false;
        }
    }
    else {
        if(debounceInverso(IN4_GPIO_Port, IN4_Pin)) {
            flagEmergencia1 = true;
        }
    }

    if(flagEmergencia2) {
        if(debounce(IN5_GPIO_Port, IN5_Pin)) {
            flagEmergencia2 = false;
        }
    }
    else {
        if(debounceInverso(IN5_GPIO_Port, IN5_Pin)) {
            flagEmergencia2 = true;
        }
    }

    flagEmergencia = flagEmergencia1 || flagEmergencia2;

    if(flagMembrana1) {
        if(debounce(IN6_GPIO_Port, IN6_Pin)) {
            flagMembrana1 = false;
        }
    }
    else {
        if(debounceInverso(IN6_GPIO_Port, IN6_Pin)) {
            flagMembrana1 = true;
        }
    }

    if(flagMembrana2) {
        if(debounce(IN7_GPIO_Port, IN7_Pin)) {
            flagMembrana2 = false;
        }
    }
    else {
        if(debounceInverso(IN7_GPIO_Port, IN7_Pin)) {
            flagMembrana2 = true;
        }
    }
}
/*==============================================================================
FIM DO ARQUIVO
==============================================================================*/