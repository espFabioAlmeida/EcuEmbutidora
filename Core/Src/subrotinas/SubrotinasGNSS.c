///////////////////////////////////////////////////////////////////////////////
//ARQUIVO:    SubrotinasGNSS.c
//AUTOR:      Fábio Almeida
//CRIADO:     29/12/2026
//OBSERVAÇÕES:
////////////////////////////////////////////////////////////////////////////////
#include "main.h"
#include "global.h"
/*==============================================================================
CONSTANTES
==============================================================================*/
#define GNSS_DADO_VALIDO 'A'
#define QUANTIDADE_SEPARADORES_GNRMC 13
#define QUANTIDADE_SEPARADORES_GNVTG 9

#define GPS_ESCALA_DECIMAL 1000000ULL
/*==============================================================================
CONVERTE GPS PARA GOOGLE MAPS
==============================================================================*/
void converteGPSGoogleMaps() {
    uint64_t latitude;
    uint64_t longitude;

    // Converte latitude para graus decimais (6 casas)
    latitude = (uint64_t) posicaoAtualGNSS.latitudeGraus * GPS_ESCALA_DECIMAL;

    latitude += (
        ((uint64_t)posicaoAtualGNSS.latitudeMinutos * 60 +
         posicaoAtualGNSS.latitudeSegundos) * GPS_ESCALA_DECIMAL + 1800
    ) / 3600;

    // Converte longitude para graus decimais (6 casas)
    longitude = (uint64_t)posicaoAtualGNSS.longitudeGraus * GPS_ESCALA_DECIMAL;

    longitude += (
        ((uint64_t)posicaoAtualGNSS.longitudeMinutos * 60 +
         posicaoAtualGNSS.longitudeSegundos) * GPS_ESCALA_DECIMAL + 1800
    ) / 3600;

    // Separa parte inteira e decimal
    posicaoAtualGoogleMaps->latitudeInteiro = latitude / GPS_ESCALA_DECIMAL;
    posicaoAtualGoogleMaps->latitudeDecimal = latitude % GPS_ESCALA_DECIMAL;

    posicaoAtualGoogleMaps->longitudeInteiro = longitude / GPS_ESCALA_DECIMAL;
    posicaoAtualGoogleMaps->longitudeDecimal = longitude % GPS_ESCALA_DECIMAL;

    // Identifica hemisférios
    posicaoAtualGoogleMaps->isNorte = (posicaoAtualGNSS.hemisferio == 'N') ? 1 : 0;
    posicaoAtualGoogleMaps->isLeste = (posicaoAtualGNSS.indicadorWE == 'E') ? 1 : 0;
}
/*==============================================================================
TRANSFORMA FRACAO DE MINUTOS PARA SEGUNDOS
==============================================================================*/
uint32_t converteFracaoMinutos(uint32_t fracaoMinutos) {
	//x(60.000/1.000.000) => x(6/100)
	fracaoMinutos *= 6;
	fracaoMinutos /= 100;
	return fracaoMinutos;
}
/*==============================================================================
ZERA DADOS GNSS
==============================================================================*/
void zeraDadosGNSS() {
	dataHoraAtualGNSS.hora = 0;
	dataHoraAtualGNSS.minuto = 0;
	dataHoraAtualGNSS.segundo = 0;
	dataHoraAtualGNSS.dia = 0;
	dataHoraAtualGNSS.mes = 0;
	dataHoraAtualGNSS.ano = 0;

	posicaoAtualGNSS.latitudeGraus = 0;
	posicaoAtualGNSS.latitudeMinutos = 0;
	posicaoAtualGNSS.latitudeSegundos = 0;
	posicaoAtualGNSS.hemisferio = 'N';
	posicaoAtualGNSS.longitudeGraus = 0;
	posicaoAtualGNSS.longitudeMinutos = 0;
	posicaoAtualGNSS.longitudeSegundos = 0;
	posicaoAtualGNSS.indicadorWE = 'E';
	
	statusGNSS = GNSS_SEM_POSICAO;
}
/*==============================================================================
POSICIONA PONTEIRO
==============================================================================*/
uint16_t posicionaPonteiroGNSS(uint16_t ponteiroAtual, uint8_t quantidadeSepardor) {
	for(uint8_t i = 0; i < quantidadeSepardor; i ++) {
		for(; bufferGNSS[ponteiroAtual] != ','; ponteiroAtual ++) {
			if(ponteiroAtual > TAMANHO_BUFFER_GNSS) {
				return 0;
			}
		}
		ponteiroAtual ++;
	}

	return ponteiroAtual;
}
/*==============================================================================
PROTOCOLO GNRMC
==============================================================================*/
uint8_t leituraGNRMC() {
	signed long index = indexOf(bufferGNSS, "$GNRMC");

	if(index >= 0) {
		uint8_t separadores = 0;

		for(uint16_t i = index; bufferGNSS[i] != 0x0A; i ++) { //Valida se o comando possui um final (0x0A)
			if(i >= TAMANHO_BUFFER_GNSS) { //Caso chegue no fim do buffer, sem encontrar o 0x0A invalida comando
				flagPacoteGNSS = false;
				return false;
			}

			if(bufferGNSS[i] == ',') { //conta quantidade de separadores
				separadores ++;
			}
		}


		if(separadores != QUANTIDADE_SEPARADORES_GNRMC) { //Esse comando possui 13 separadores
			flagPacoteGNSS = false;
			return false;
		}

		contadorTimeoutGNSS = TIMEOUT_GNSS;

		index = posicionaPonteiroGNSS(index, 2);

		//bufferGNSS[index] = GNSS_DADO_VALIDO; //debugger

		if(bufferGNSS[index] == GNSS_DADO_VALIDO) {
			uint32_t fracaoMinutos = 0;
			index -= 11;
			dataHoraAtualGNSS.hora = charToByte(bufferGNSS[index]) * 10;
			dataHoraAtualGNSS.hora += charToByte(bufferGNSS[index + 1]);
			dataHoraAtualGNSS.minuto = charToByte(bufferGNSS[index + 2]) * 10;
			dataHoraAtualGNSS.minuto += charToByte(bufferGNSS[index + 3]);
			dataHoraAtualGNSS.segundo = charToByte(bufferGNSS[index + 4]) * 10;
			dataHoraAtualGNSS.segundo += charToByte(bufferGNSS[index + 5]);

			index += 13;
			posicaoAtualGNSS.latitudeGraus = charToByte(bufferGNSS[index]) * 10;
			posicaoAtualGNSS.latitudeGraus += charToByte(bufferGNSS[index + 1]);
			posicaoAtualGNSS.latitudeMinutos = charToByte(bufferGNSS[index + 2]) * 10;
			posicaoAtualGNSS.latitudeMinutos += charToByte(bufferGNSS[index + 3]);

			index += 5;
			for(uint8_t i = 0; i < 6; i ++) {
				fracaoMinutos *= 10;
				fracaoMinutos += charToByte(bufferGNSS[index + i]);
			}
			posicaoAtualGNSS.latitudeSegundos = converteFracaoMinutos(fracaoMinutos);

			index += 7;
			posicaoAtualGNSS.hemisferio = bufferGNSS[index];
			if(posicaoAtualGNSS.hemisferio != 'S' && posicaoAtualGNSS.hemisferio != 'N') {
				posicaoAtualGNSS.hemisferio = 'S';
			}

			index += 2;
			posicaoAtualGNSS.longitudeGraus = charToByte(bufferGNSS[index]) * 100;
			posicaoAtualGNSS.longitudeGraus += charToByte(bufferGNSS[index + 1]) * 10;
			posicaoAtualGNSS.longitudeGraus += charToByte(bufferGNSS[index + 2]);
			posicaoAtualGNSS.longitudeMinutos = charToByte(bufferGNSS[index + 3]) * 10;
			posicaoAtualGNSS.longitudeMinutos += charToByte(bufferGNSS[index + 4]);

			index += 6;
			fracaoMinutos = 0;
			for(uint8_t i = 0; i < 6; i ++) {
				fracaoMinutos *= 10;
				fracaoMinutos += charToByte(bufferGNSS[index + i]);
			}
			posicaoAtualGNSS.longitudeSegundos = converteFracaoMinutos(fracaoMinutos);

			index += 7;
			posicaoAtualGNSS.indicadorWE = bufferGNSS[index];
			if(posicaoAtualGNSS.indicadorWE != 'E' && posicaoAtualGNSS.indicadorWE != 'W') {
				posicaoAtualGNSS.indicadorWE = 'W';
			}

			index = posicionaPonteiroGNSS(index, 3);
			dataHoraAtualGNSS.dia = charToByte(bufferGNSS[index]) * 10;
			dataHoraAtualGNSS.dia += charToByte(bufferGNSS[index + 1]);
			dataHoraAtualGNSS.mes = charToByte(bufferGNSS[index + 2]) * 10;
			dataHoraAtualGNSS.mes += charToByte(bufferGNSS[index + 3]);
			dataHoraAtualGNSS.ano = charToByte(bufferGNSS[index + 4]) * 10;
			dataHoraAtualGNSS.ano += charToByte(bufferGNSS[index + 5]);

			return true;
		}
		else {
			zeraDadosGNSS();
		}
	}

	return false;
}
/*==============================================================================
RECEBE GNSS
==============================================================================*/
void recebeGNSS() {

	if(flagPacoteGNSS) {
		if(leituraGNRMC()) {
			statusGNSS = GNSS_OK;
		}
		flagPacoteGNSS = false;
	}

	if(!contadorTimeoutGNSS) {
		zeraDadosGNSS();
		statusGNSS = GNSS_FALHA;
	}
}
/*==============================================================================
FIM DO ARQUIVO
==============================================================================*/