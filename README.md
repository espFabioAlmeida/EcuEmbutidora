# ECU Embutidora
Projeto Automasensor Ecu Embutidora <br>

# Entradas Digitais
IN1: Livre <br>
IN2: Livre <br>
IN3: Sensor de fluxo (presença de material) <br>
IN4: Botão de Emergência 1 <br>
IN5: Botão de Emergência 2 <br>
IN6: Membrana 1 <br>
IN7: Membrana 2 <br>
IN8: Livre <br>
IN9: Livre <br>
IN10: Livre <br>

# Relés 
Rele 1: Acionamento motor de alimentação <br>
Rele 2: Livre <br>
Rele 3: Livre <br>
Rele 4: Emergência <br>

# Escopo
Recebe os comandos e configurações da IHM (RS485). <br>
A IHM inicia o comando para iniciar um novo enchimento. A ECU inicia um totalizador de material no silo bolsa. A ECU também começa a buscar a posição do GPS. <br>
A ECU monitora o Sensor de fluxo, enquanto possui sinal incrementa o totalizador conforme o configurado na IHM (quantidade de material por minuto). Caso o sinal saia para de incrementar. <br>
A ECU monitora as membranas, quando AS DUAS estão acionadas deve comandar para que a máquina ande, através do motor hidráulico (CAN). E só vai parar quando AS DUAS membras desacionarem. <br>
Quando a IHM informa que o enchimento terminou, a ECU para de monitorar os sensores e aciona o motor hidráulico somente se comandado pela IHM (override). <br>
O acionamento do motor hidraulico também pode ser feito de forma manual durante o enchimento, se sobreponto ao comandado pelas membranas. <br>
A IHM também aciona o Motor de alimentação (Relé 1), de forma independente. <br>
Ao iniciar uma operação a IHM deve informar qual semente está configurada, para a ECU repassar para a PLMUG. <br>
A ECU também monitora a temperatura e umidade através da PLMUG. <br>
A porta CAN conta com um módulo de potência CAN para acionamento do motor e uma CAN Motor V3 para direção. <br>
O motor hidráulico pode ser acionada em ambas as direções pelo override. <br>
A velocidade do acionamento é definida pela IHM. <br>

# Tabela Sementes PLMUG
0: SOJA <br>
1: AVEIA BRANCA <br>
2: AVEIA PRETA <br>
3: TRIGO <br>
4: MILHO <br>
5: FEIJAO <br>
6: ARROZ <br>
7: MILHETO <br>
8: AZEVEM <br>
9: SORGO <br>

# Protocolo IHM
Protocolo funciona com a IHM solicitando informação e a ECU respondendo. <br>
O comando 1 serve para atualização e deve ser enviado de forma periódica, mas talvez não mais do que 2x por segundo. <br>
Estrutura do comando: $,COMANDO,DADOS,\r\n <br>
<br>
Comando 1: $,01,CMD_ENCHIMENTO,MOTOR_ROSCA,MOTOR_HIDRAULICO,TIPO_SEMENTE, <br>
CMD_ENCHIMENTO: 0=sem alteração, 1=Iniciar Enchimento, 2=Finalizar Enchimento <br>
MOTOR_ROSCA: 0=desligado e 1=ligado <br>
MOTOR_HIDRAULICO: 0=automático (membranas), 1=forçar parar, 2=forçar avanço, 3=forçar recuo <br>
TIPO_SEMENTE: Conforme tabela PLMUG <br>
Resposta: $,01,STS_ENCHIMENTO,STS_MOTOR_ROSCA,STS_ROSCA,STS_ACIONAMENTO_MOTOR_HIDRAULICO,STS_MOTOR_HIDRAULICO,TIPO_SEMENTE,TEMPERATURA,UMIDADE,TOTALIZADOR_MATERIAL,LATITUDE_GNSS,LONGITUDE_GNSS,EMERGENCIA_1,EMERGENCIA_2,FALHA_GNSS,FALHA_MODULO_POTENCIA,FALHA_MOTOR_CAN,FALHA_PLMUG,
STS_ENCHIMENTO: 1=Enchimento em curso, 2=Stadby <br>
STS_MOTOR_ROSCA: 0=desligado e 1=ligado <br>
STS_ROSCA: 0=sem material (trabalhando a seco) e 1=com material <br>
STS_ACIONAMENTO_MOTOR_HIDRAULICO: 0=automático (membranas), 1=forçar parar, 2=forçar avanço, 3=forçar recuo <br>
STS_MOTOR_HIDRAULICO: 0=parado, 1=avançando e 2=recuando <br>
TIPO_SEMENTE: conforme tabela plmug <br>
TEMPERATURA e UMIDADE: reporte da plmug <br>
TOTALIZADOR_MATERIAL: totalizador atual do enchimento, caso esteja em standby reporta o ultimo, só vai zerar quando iniciar um novo. <br>
LATITUDE_GNSS e LONGITUDE_GNSS: Posição GPS, já no padrão google maps. <br>
EMERGENCIA_1 e EMERGENCIA_2: 0=normal e 1=emergência acionada. <br>
FALHA_GNSS: 0=normal, 1=sem posição gnss, mas funcionando e 2=mal funcionamento do modulo. <br>
FALHA_MODULO_POTENCIA, FALHA_MOTOR_CAN, FALHA_PLMUG: 0=normal e 1=módulo não responde, problema físico. <br>
<br>
Comando 2: $,02,MATERIAL_POR_MIN,PERCENTUAL_MOTOR,HORARIO,DATA, <br>
MATERIAL_POR_MIN: Valor do material por minuto. Até 9 dígitos. <br>
PERCENTUAL_MOTOR: Percentual do motor no formato 123 (12,3%). O valor mínimo de ver 100 (10%). <br>
HORARIO: Horario no formato HH:MM:SS (separar com ':') <br>
DATA: Data no formato DD/MM/AA (separar com '/') <br>
Resposta: Mesmo formato do que foi enviado. <br>
<br>
Comando 3: $,03, (Configurações salvas) <br>
Resposta: Mesmo formato do comando 2. <br>
<br>
