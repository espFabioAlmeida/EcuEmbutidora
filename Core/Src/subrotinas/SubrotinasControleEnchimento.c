///////////////////////////////////////////////////////////////////////////////
//ARQUIVO:    SubrotinasControleEnchimento.c
//AUTOR:      Fábio Almeida
//CRIADO:     29/12/2026
//OBSERVAÇÕES:
////////////////////////////////////////////////////////////////////////////////
#include "main.h"
#include "global.h"
/*==============================================================================
INCREMENTA O TOTALIZADOR
==============================================================================*/
void incrementaTotalizador() { //Deve chamar a função a cada 1s
    if(flagEnchimento && statusSensorRosca == SENSOR_ROSCA_COM_MATERIAL) {
        totalizadorMaterialGramas += materialPorSegundo;

        if(totalizadorMaterialGramas >= 1000) {
            totalizadorMaterial += totalizadorMaterialGramas / 1000;
            totalizadorMaterialGramas %= 1000;
            salvarTotalizadorBackupsRegisters();
        }
    }
}
/*==============================================================================
ZERA O TOTALIZADOR
==============================================================================*/
void zeraTotalizador() {
    totalizadorMaterial = 0;
    totalizadorMaterialGramas = 0;
    salvarTotalizadorBackupsRegisters();
}
/*==============================================================================
CALCULA ACIONAMENTO MOTOR HIDRAULICO
==============================================================================*/
uint16_t calculaAcionamentoMotorHidraulico() {
    uint32_t acionamento = velocidadeMotorHidraulicoPercentual;
    acionamento *= 4095; //maximo pwm
    acionamento /= 1000; //percentual (x10) 1000 = 100%
    return (uint16_t)acionamento;
}
/*==============================================================================
ACIONAMENTO MOTOR HIDRAULICO
==============================================================================*/
void acionamentoMotorHidraulico() {

    if(flagEmergencia) {
        velocidadeMotorHidraulico = 0;
        statusMotorHidraulico = MOTOR_HIDRAULICO_PARADO;
        return;
    }

    switch(comandoMotorHidraulico) {
        case MOTOR_HIDRAULICO_AUTOMATICO:
            if(flagEnchimento) {
                if(flagMembrana1 && flagMembrana2) { //tem que reposicionar
                    velocidadeMotorHidraulico = calculaAcionamentoMotorHidraulico();
                    statusMotorHidraulico = MOTOR_HIDRAULICO_AVANCANDO;
                }
                else if(!flagMembrana1 && !flagMembrana2) { //tem que parar
                    velocidadeMotorHidraulico = 0;
                    statusMotorHidraulico = MOTOR_HIDRAULICO_PARADO;
                }
            }
            else {
                velocidadeMotorHidraulico = 0;
                statusMotorHidraulico = MOTOR_HIDRAULICO_PARADO;
            }
            break;

        case MOTOR_HIDRAULICO_PARAR:
            velocidadeMotorHidraulico = 0;
            statusMotorHidraulico = MOTOR_HIDRAULICO_PARADO;
            break;

        case MOTOR_HIDRAULICO_AVANCAR:
            velocidadeMotorHidraulico = calculaAcionamentoMotorHidraulico();
            statusMotorHidraulico = MOTOR_HIDRAULICO_AVANCANDO;
            break;

        case MOTOR_HIDRAULICO_RECUAR:
            velocidadeMotorHidraulico = calculaAcionamentoMotorHidraulico();
            statusMotorHidraulico = MOTOR_HIDRAULICO_RECUANDO;
            break;
    }
}
/*==============================================================================
FIM DO ARQUIVO
==============================================================================*/