///////////////////////////////////////////////////////////////////////////////
//ARQUIVO:    SubtorinasReles.c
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
ACIONAMENTO DOS RELES
==============================================================================*/
void acionamentoReles() {
    if(flagEmergencia) {
        off(RELE1_GPIO_Port, RELE1_Pin);
        off(RELE2_GPIO_Port, RELE2_Pin);
        off(RELE3_GPIO_Port, RELE3_Pin);
        on(RELE4_GPIO_Port, RELE4_Pin); //indica emergencia 
        return;
    }

    off(RELE4_GPIO_Port, RELE4_Pin); 
    setPin(RELE1_GPIO_Port, RELE1_Pin, flagMotorRosca);

    off(RELE2_GPIO_Port, RELE2_Pin); //sem função
    off(RELE3_GPIO_Port, RELE3_Pin);
}
/*==============================================================================
FIM DO ARQUIVO
==============================================================================*/
