///////////////////////////////////////////////////////////////////////////////
//ARQUIVO:    SubrotinasPLMUG.c
//AUTOR:      Fábio Almeida
//CRIADO:     29/12/2026
//OBSERVAÇÕES:
////////////////////////////////////////////////////////////////////////////////
#include "main.h"
#include "global.h"
#include "modbusCRC.h"
/*==============================================================================
CONSTANTES
==============================================================================*/
#define ENDERECO_PLMUG 0x1E
#define COMANDO_READ_COILS 0x01
#define COMANDO_WRITE_COILS 0x0F
#define COMANDO_READ_WORD 0x03
#define COMANDO_WRITE_WORD 0x10
/*==============================================================================
CALCULA CRC TX              
==============================================================================*/ 
void calculaCRCTX(uint8_t size) {
   uint8_t index = 0;
   crcMsb = 0xFF;
   crcLsb = 0xFF;
   
   for(uint8_t i = 0; i < size; i ++) {
      index = crcMsb ^ bufferEnviaPLMUG[i];
      crcMsb = TAB_CRC_MSB[index] ^ crcLsb;
      crcLsb = TAB_CRC_LSB[index];
   }
}
/*==============================================================================
CALCULA CRC RX             
==============================================================================*/ 
void calculaCRCRX(uint8_t size) {
   uint8_t index = 0;
   crcMsb = 0xFF;
   crcLsb = 0xFF;
   
   for(uint8_t i = 0; i < size; i ++) {
      index = crcMsb ^ bufferPLMUG[i];
      crcMsb = TAB_CRC_MSB[index] ^ crcLsb;
      crcLsb = TAB_CRC_LSB[index];
   }
}
/*==============================================================================
VALIDACAO DE DADOS RECEBIDOS           
==============================================================================*/ 
uint8_t validacaoDados() {
   //Calcula CRC
   calculaCRCRX(tamanhoPacoteRecebidoPLMUG - 2); 
   
   //Verificacao do CRC 
   if(!(bufferPLMUG[tamanhoPacoteRecebidoPLMUG - 2] == crcMsb && bufferPLMUG[tamanhoPacoteRecebidoPLMUG - 1] == crcLsb))  {
      HAL_UART_Transmit(&huart8, "Falha no CRC", strlen("Falha no CRC"), 200);     
      return false;
   }
   
   //Verificacao do endereco
   if(bufferPLMUG[0] != ENDERECO_PLMUG) {
      HAL_UART_Transmit(&huart8, "Falha no Endereco", strlen("Falha no Endereco"), 200);
      return false;
   }
   
   //Verificacao dos comandos
   if(bufferPLMUG[1] != COMANDO_READ_COILS && bufferPLMUG[1] != COMANDO_WRITE_COILS
   && bufferPLMUG[1] != COMANDO_READ_WORD && bufferPLMUG[1] != COMANDO_WRITE_WORD)  {
      HAL_UART_Transmit(&huart8, "Falha no Comando", strlen("Falha no Comando"), 200);
      return false;
   }
   
   return true;
}
/*==============================================================================
ENVIA PACOTE MODBUS            
==============================================================================*/ 
void enviaModbus(uint8_t size) {
   calculaCRCTX(size);
   
   bufferEnviaPLMUG[size] = crcMsb;
   bufferEnviaPLMUG[size + 1] = crcLsb; 
   
   HAL_UART_Transmit(&huart1, bufferEnviaPLMUG, size + 2, 200);
   HAL_UART_Transmit(&huart8, bufferEnviaPLMUG, size + 2, 200); //debugger
}
/*==============================================================================
LEITURA DE TEMPERATURA E UMIDADE NA PLMUG-01 
==============================================================================*/ 
void leituraTemperaturaUmidade() { 
   umidade = make16(bufferPLMUG[3], bufferPLMUG[4]);
   temperatura = make16(bufferPLMUG[5], bufferPLMUG[6]);
}
/*==============================================================================
ESCRITA DA SELECAO DE GRAOS NA PLMUG-01
==============================================================================*/ 
void enviaEscritaSelecaoGraos() { 
   bufferEnviaPLMUG[0] = ENDERECO_PLMUG;
   bufferEnviaPLMUG[1] = COMANDO_WRITE_WORD;
   bufferEnviaPLMUG[2] = 0x00;
   bufferEnviaPLMUG[3] = 0x02; //Endereco
   bufferEnviaPLMUG[4] = 0x00;
   bufferEnviaPLMUG[5] = 0x01;
   bufferEnviaPLMUG[6] = 0x02;
   bufferEnviaPLMUG[7] = 0x00;
   bufferEnviaPLMUG[8] = tipoSementePLMUG;

   enviaModbus(9);
}
/*==============================================================================
ENVIA SOLICITACAO DE TEMPERATURA E UMIDADE PLMUG  
==============================================================================*/ 
void enviaPLMUG() {  
   bufferEnviaPLMUG[0] = ENDERECO_PLMUG;
   bufferEnviaPLMUG[1] = COMANDO_READ_WORD;
   bufferEnviaPLMUG[2] = 0x00;
   bufferEnviaPLMUG[3] = 0x00; //Endereco de umidade na PLMUG-01
   bufferEnviaPLMUG[4] = 0x00;
   bufferEnviaPLMUG[5] = 0x02; //Solicita 2 dados (umidade, temperatura)
   
   enviaModbus(6); //enviaModbus agora usa bufferEnviaPLMUG
}
/*==============================================================================
INTERPRETACAO DO PACOTE RECEBIDO NA MODBUS - PLMUG            
==============================================================================*/ 
void recebePLMUG() {
    if(flagPacotePLMUG) {
        if(validacaoDados()) {
            if(bufferPLMUG[0] == ENDERECO_PLMUG) {  
                contadorTimeoutPLMUG = TIMEOUT_PLMUG;

                switch(bufferPLMUG[1]) {
                    case COMANDO_READ_WORD:
                        leituraTemperaturaUmidade();  
                        enviaEscritaSelecaoGraos();
                        break; 

                    case COMANDO_WRITE_WORD:
                        //nada a fazer por hora
                        break;
                }
            }
        }

        flagPacotePLMUG = false;
        apagaBufferPLMUG();
    }

}
/*==============================================================================
FIM DO ARQUIVO
==============================================================================*/
