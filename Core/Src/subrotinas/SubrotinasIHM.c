///////////////////////////////////////////////////////////////////////////////
//ARQUIVO:    SubrotinasIHM.c
//AUTOR:      Fábio Almeida
//CRIADO:     29/12/2026
//OBSERVAÇÕES:
////////////////////////////////////////////////////////////////////////////////
#include "main.h"
#include "global.h"
/*==============================================================================
RESPOSTA IHM
==============================================================================*/
void enviaRespostaIHM(uint8_t comando) {
    apagaBufferEnvioIHM();

    strcat(bufferEnviaIHM, "$,");
	sprintfIHM(comando, 2);
	strcat(bufferEnviaIHM, ",");

    switch(comando) {
        case 1:
            converteGPSGoogleMaps();

            //status operação
            if(flagEnchimento) {
                strcat(bufferEnviaIHM, "1,");
            }
            else {
                strcat(bufferEnviaIHM, "2,");
            }
            sprintfIHM(flagMotorRosca, 0);
            strcat(bufferEnviaIHM, ",");
            sprintfIHM(statusSensorRosca, 0);
            strcat(bufferEnviaIHM, ",");
            sprintfIHM(comandoMotorHidraulico, 0); //feedback do comando
            strcat(bufferEnviaIHM, ",");
            sprintfIHM(statusMotorHidraulico, 0); //sentido do acionamento do motor
            strcat(bufferEnviaIHM, ",");

            //variaveis gerais
            sprintfIHM(tipoSementePLMUG, 0);
            strcat(bufferEnviaIHM, ",");
            sprintfIHM(temperatura, 0);
            strcat(bufferEnviaIHM, ",");
            sprintfIHM(umidade, 0);
            strcat(bufferEnviaIHM, ",");
            sprintfIHM(totalizadorMaterial, 0);
            strcat(bufferEnviaIHM, ",");

            //posicao GPS Google Maps
            if(!posicaoAtualGoogleMaps.isNorte) {
                strcat(bufferEnviaIHM, "-");
            }
            sprintfIHM(posicaoAtualGoogleMaps.latitudeInteiro, 0);
            strcat(bufferEnviaIHM, ".");
            sprintfIHM(posicaoAtualGoogleMaps.latitudeDecimal, 0);
            strcat(bufferEnviaIHM, " ");
            if(!posicaoAtualGoogleMaps.isLeste) {
                strcat(bufferEnviaIHM, "-");
            }
            sprintfIHM(posicaoAtualGoogleMaps.longitudeInteiro, 0);
            strcat(bufferEnviaIHM, ".");
            sprintfIHM(posicaoAtualGoogleMaps.longitudeDecimal, 0);
            strcat(bufferEnviaIHM, ",");

            //emergencias e falhas
            sprintfIHM(flagEmergencia1, 0);
            strcat(bufferEnviaIHM, ",");
            sprintfIHM(flagEmergencia2, 0);
            strcat(bufferEnviaIHM, ",");
            sprintfIHM(statusGNSS, 0);
            strcat(bufferEnviaIHM, ",");
            if(contadorTimeoutModuloPotencia) {    
                strcat(bufferEnviaIHM, "0,");
            }
            else {
                strcat(bufferEnviaIHM, "1,");
            }
            strcat(bufferEnviaIHM, "0,"); //Motor CAN não tem como informar status, sempre envia OK 
            if(contadorTimeoutPLMUG) {    
                strcat(bufferEnviaIHM, "0,");
            }
            else {
                strcat(bufferEnviaIHM, "1,");
            }

            break;

        case 2:
        case 3:
            readRTC();
            sprintfIHM(materialPorMinuto, 0);
            strcat(bufferEnviaIHM, ",");
            sprintfIHM(velocidadeMotorHidraulicoPercentual, 0);
            strcat(bufferEnviaIHM, ",");

            sprintfIHM(sTime.Hours, 2);
            strcat(bufferEnviaIHM, ":");
            sprintfIHM(sTime.Minutes, 2);
            strcat(bufferEnviaIHM, ":");
            sprintfIHM(sTime.Seconds, 2);
            strcat(bufferEnviaIHM, ",");
            sprintfIHM(sDate.Date, 2);
            strcat(bufferEnviaIHM, "/");
            sprintfIHM(sDate.Month, 2);
            strcat(bufferEnviaIHM, "/");
            sprintfIHM(sDate.Year, 2);
            strcat(bufferEnviaIHM, ",");

            break;
    }

    strcat(bufferEnviaIHM, "\n");
    HAL_UART_Transmit(&huart6, bufferEnviaIHM, strlen(bufferEnviaIHM), 200);
}
/*==============================================================================
RECEBE ATUALIZAÇÃO
==============================================================================*/
static void recebeAtualizacoes(int16_t offset) {
    uint8_t comandoEnchimento = charToByte(bufferIHM[offset + 5]);

    switch(comandoEnchimento) {
        case ENCHIMENTO_INICIAR:
            if(!flagEnchimento) {
                flagEnchimento = true;  
                zeraTotalizador();
                //TODO SALVAR ENCHIMENTO
            }
            break;

        case ENCHIMENTO_FINALZIAR:
            if(flagEnchimento) {
                flagEnchimento = false;
                //TODO SALVAR ENCHIMENTO
            }
            break;
    }

    if(bufferIHM[offset + 7] == '1') {
        flagMotorRosca = true;
    }
    else {
        flagMotorRosca = false;
    }

    comandoMotorHidraulico = charToByte(bufferIHM[offset + 9]);
    if(comandoMotorHidraulico >= ERRO_COMANDO_MOTOR_HIDRAULICO) {
        comandoMotorHidraulico = MOTOR_HIDRAULICO_AUTOMATICO; // Define automatico caso de erro
    }

    tipoSementePLMUG = charToByte(bufferIHM[offset + 11]);
    if(tipoSementePLMUG >= ERRO_SEMENTES_PLMUG) {
        tipoSementePLMUG = SOJA; // Define soja caso de erro
    }
    //TODO SALVAR SEMENTES

    enviaRespostaIHM(1);
}
/*==============================================================================
RECEBE CONFIGURAÇÕES
==============================================================================*/
static void recebeConfiguracoes(int16_t offset) {
    uint8_t variaviesRTC[6]; // hora, minuto, segundo, dia, mes, ano

    materialPorMinuto = 0;
    for(uint16_t i = offset + 5; i < TAMANHO_BUFFER_IHM; i++) {
        if(isNumber(bufferIHM[i])) {
            materialPorMinuto = materialPorMinuto * 10 + charToByte(bufferIHM[i]);
        }
        else {
            offset = i;
            i = TAMANHO_BUFFER_IHM; // Sai do loop após encontrar o primeiro caractere não numérico
        }
    }
    //TODO SALVAR materialPorMinuto

    velocidadeMotorHidraulicoPercentual = 0;

    for(uint16_t i = offset + 1; i < TAMANHO_BUFFER_IHM; i++) {
        if(isNumber(bufferIHM[i])) {
            velocidadeMotorHidraulicoPercentual = velocidadeMotorHidraulicoPercentual * 10 + charToByte(bufferIHM[i]);
        }
        else {
            offset = i;
            i = TAMANHO_BUFFER_IHM; // Sai do loop após encontrar o primeiro caractere não numérico
        }
    }
    //TODO SALVAR velocidadeMotorHidraulicoPercentual

    for(uint8_t i = 0; i < 6; i++) {
        for(uint16_t i = offset + 1; i < TAMANHO_BUFFER_IHM; i++) {
            if(isNumber(bufferIHM[i])) {
                variaviesRTC[i] = variaviesRTC[i] * 10 + charToByte(bufferIHM[i]);
            }
            else {
                offset = i;
                i = TAMANHO_BUFFER_IHM; // Sai do loop após encontrar o primeiro caractere não numérico
            }
        }
    }

    writeRTC(variaviesRTC[0], variaviesRTC[1], variaviesRTC[2], variaviesRTC[3], RTC_WEEKDAY_MONDAY, 
        variaviesRTC[4], variaviesRTC[5]);

    enviaRespostaIHM(2);
}
/*==============================================================================
RECEBE IHM
==============================================================================*/
void recebeIHM() {
    if(!flagPacoteIHM) {
        return;
    }

    int16_t offset = indexOf(bufferIHM, "$,");

    if(offset >= 0) {
        uint8_t comando = charToByte(bufferIHM[offset + 2]) * 10;
        comando += charToByte(bufferIHM[offset + 3]);

        switch(comando) {
            case 1: //Comando de atualização
                recebeAtualizacoes(offset);
                break;

            case 2: //Comando de configurações
                recebeConfiguracoes(offset);
                break;

            case 3: //Comando de leitura das configurações
                enviaRespostaIHM(3);
                break;
        }
    }

    apagaBufferIHM();
    flagPacoteIHM = false;
}
/*==============================================================================
FIM DO ARQUIVO
==============================================================================*/