// Credenciais geradas no painel do Blynk (devem ficar no topo do código)
#define BLYNK_TEMPLATE_ID "TMPL2TKpAn02w"
#define BLYNK_TEMPLATE_NAME "Casa Autonoma"
#define BLYNK_AUTH_TOKEN "pkdS3d6KpdafbY3GeAwdGby1XgEq2zTd"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// Dados da sua rede Wi-Fi (precisa ser 2.4 GHz)
const char* ssid = "Galaxy A35 5G 025A";
const char* pass = "aemu24jmknvqqav";

// ---------------------------------------------------------
// DEFINIÇÃO DE PINOS
// ---------------------------------------------------------
const int PIN_SENS_CHUVA   = 32; 
//const int PIN_SENS_UMIDADE = 35; 
//const int PIN_SENS_LUZ     = 32; 
//const int PIN_SENS_GAS     = 33; 

//const int PIN_RELE = 23; 
//const int PIN_BUZZER       = 14; 
const int PIN_LED = 2;

// ---------------------------------------------------------
// PARÂMETROS DE CONFIGURAÇÃO (Atualizados pelo seu Site)
// ---------------------------------------------------------
int lim_chuva   = 1500; 
int lim_umidade = 2000; 
int lim_luz     = 3000; 
int lim_gas     = 1000; 

unsigned long tempoAnterior = 0;
const long intervaloLeitura = 500;

// ---------------------------------------------------------
// RECEBIMENTO DE DADOS VINDOS DO SITE (VIA BLYNK)
// ---------------------------------------------------------
BLYNK_CONNECTED() {
  Blynk.syncAll();
}

BLYNK_WRITE(V0) {
  lim_chuva = param.asInt();
  Serial.print("Novo limite de chuva: ");
  Serial.println(lim_chuva);
}

BLYNK_WRITE(V1) {
  lim_umidade = param.asInt();
  Serial.print("Novo limite de umidade: ");
  Serial.println(lim_umidade);
}

BLYNK_WRITE(V2) {
  lim_luz = param.asInt();
  Serial.print("Novo limite de luz: ");
  Serial.println(lim_luz);
}

BLYNK_WRITE(V3) {
  lim_gas = param.asInt();
  Serial.print("Novo limite de gas: ");
  Serial.println(lim_gas);
}

// ---------------------------------------------------------
// SETUP
// ---------------------------------------------------------
void setup() {
  Serial.begin(115200);

  /* pinMode(PIN_RELE_TELHADO, OUTPUT);
  pinMode(PIN_RELE_REGA, OUTPUT);
  pinMode(PIN_RELE_LUZ, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  digitalWrite(PIN_RELE_TELHADO, HIGH);
  digitalWrite(PIN_RELE_REGA, HIGH);
  digitalWrite(PIN_RELE_LUZ, HIGH);
  digitalWrite(PIN_BUZZER, LOW); 
  */

  pinMode(PIN_SENS_CHUVA, INPUT_PULLDOWN); // Corrigido: INPUT com N
  pinMode(PIN_LED, OUTPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

// ---------------------------------------------------------
// LOOP PRINCIPAL
// ---------------------------------------------------------
void loop() {
  Blynk.run();

  unsigned long tempoAtual = millis();

  if (tempoAtual - tempoAnterior >= intervaloLeitura) {
    tempoAnterior = tempoAtual;

    //int leituraChuva = digitalRead(PIN_SENS_CHUVA) ? 4095 : 0;
    int leituraChuva = analogRead(PIN_SENS_CHUVA);

    Serial.print("Leitura Chuva: ");
    Serial.print(leituraChuva);
    Serial.print(" | Limite V0: ");
    Serial.println(lim_chuva);

    // Envia a leitura real do sensor para o Blynk Cloud (pino V0)
    Blynk.virtualWrite(V0, leituraChuva);

    // Corrigido: PIN_LED e comparado com lim_chuva (controlado pelo V0)
    digitalWrite(PIN_LED, (leituraChuva > lim_chuva) ? HIGH : LOW);

    /*int val_chuva   = analogRead(PIN_SENS_CHUVA);
    int val_umidade = analogRead(PIN_SENS_UMIDADE);
    int val_luz     = analogRead(PIN_SENS_LUZ);
    int val_gas     = analogRead(PIN_SENS_GAS);

    bool acionar_rele = (val_chuva < lim_chuva) || (val_umidade > lim_umidade) || (val_luz < lim_luz);

    digitalWrite(PIN_RELE, acionar_rele ? LOW : HIGH);
    digitalWrite(PIN_BUZZER, (val_gas > lim_gas) ? HIGH : LOW);*/
  }
}