/*
 * =============================================================
 * Simulação IoT com ESP32 - MQTT
 * =============================================================
 * 
 * Descrição:
 *   - Simula leitura de sensor de temperatura
 *   - Publica dados no tópico MQTT: casa/sala/temperatura
 *   - Assina o tópico MQTT: casa/sala/led
 *   - Ao receber "ON" ou "OFF", acende ou apaga o LED
 * 
 * Plataforma: Wokwi (simulador online)
 * Microcontrolador: ESP32
 * Bibliotecas: WiFi, PubSubClient (MQTT)
 * =============================================================
 */          

#include <WiFi.h>
#include <PubSubClient.h>

// ===================== CONFIGURAÇÕES DE REDE =====================
const char* WIFI_SSID     = "Wokwi-GUEST";    // SSID da rede WiFi (Wokwi)
const char* WIFI_PASSWORD = "";                 // Senha (vazio no Wokwi)

// ===================== CONFIGURAÇÕES MQTT ========================
const char* MQTT_BROKER   = "broker.hivemq.com"; // Broker MQTT público
const int   MQTT_PORT     = 1883;                 // Porta padrão MQTT
const char* MQTT_CLIENT_ID = "esp32_wokwi_client";

// Tópicos MQTT
const char* TOPICO_TEMPERATURA = "casa/sala/temperatura";  // Publicação
const char* TOPICO_LED         = "casa/sala/led";          // Assinatura

// ===================== PINOS DO HARDWARE =========================
const int PINO_LED        = 2;   // LED embutido do ESP32 (GPIO 2)
const int PINO_SENSOR     = 34;  // Pino analógico para sensor de temperatura

// ===================== INTERVALOS ================================
const unsigned long INTERVALO_PUBLICACAO = 5000; // Publica a cada 5 segundos
unsigned long ultimaPublicacao = 0;

// ===================== OBJETOS ===================================
WiFiClient espClient;
PubSubClient mqttClient(espClient);

// =================================================================
// FUNÇÃO: Conectar ao WiFi
// =================================================================
void conectarWiFi() {
  Serial.print("Conectando ao WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println();
  Serial.print("WiFi conectado! IP: ");
  Serial.println(WiFi.localIP());
}

// =================================================================
// FUNÇÃO: Callback - Chamada ao receber mensagem MQTT
// =================================================================
void callbackMQTT(char* topico, byte* payload, unsigned int tamanho) {
  // Converte payload para string
  String mensagem = "";
  for (unsigned int i = 0; i < tamanho; i++) {
    mensagem += (char)payload[i];
  }
  
  Serial.print("Mensagem recebida no tópico [");
  Serial.print(topico);
  Serial.print("]: ");
  Serial.println(mensagem);
  
  // Verifica se a mensagem é para o tópico do LED
  if (String(topico) == TOPICO_LED) {
    if (mensagem == "ON") {
      digitalWrite(PINO_LED, HIGH);
      Serial.println("LED LIGADO!");
    } else if (mensagem == "OFF") {
      digitalWrite(PINO_LED, LOW);
      Serial.println("LED DESLIGADO!");
    } else {
      Serial.println("Comando não reconhecido. Use 'ON' ou 'OFF'.");
    }
  }
}

// =================================================================
// FUNÇÃO: Conectar/Reconectar ao Broker MQTT
// =================================================================
void conectarMQTT() {
  while (!mqttClient.connected()) {
    Serial.print("Conectando ao broker MQTT...");
    
    if (mqttClient.connect(MQTT_CLIENT_ID)) {
      Serial.println(" Conectado!");
      
      // Assina o tópico para receber comandos do LED
      mqttClient.subscribe(TOPICO_LED);
      Serial.print("Inscrito no tópico: ");
      Serial.println(TOPICO_LED);
    } else {
      Serial.print(" Falha (rc=");
      Serial.print(mqttClient.state());
      Serial.println("). Tentando novamente em 5s...");
      delay(5000);
    }
  }
}

// =================================================================
// FUNÇÃO: Simular leitura de temperatura
// =================================================================
float lerTemperatura() {
  // Lê o valor analógico do pino do sensor
  int valorAnalogico = analogRead(PINO_SENSOR);
  
  // Converte para temperatura simulada (0-4095 -> 0-50°C)
  float temperatura = (valorAnalogico / 4095.0) * 50.0;
  
  return temperatura;
}

// =================================================================
// FUNÇÃO: Publicar temperatura no MQTT
// =================================================================
void publicarTemperatura() {
  float temperatura = lerTemperatura();
  
  // Converte float para string
  char mensagem[10];
  dtostrf(temperatura, 4, 2, mensagem);
  
  // Publica no tópico
  mqttClient.publish(TOPICO_TEMPERATURA, mensagem);
  
  Serial.print("Temperatura publicada: ");
  Serial.print(mensagem);
  Serial.println(" °C");
}

// =================================================================
// SETUP - Inicialização
// =================================================================
void setup() {
  // Inicializa comunicação serial
  Serial.begin(115200);
  Serial.println("=================================");
  Serial.println(" ESP32 - Simulação IoT com MQTT");
  Serial.println("=================================");
  
  // Configura pino do LED como saída
  pinMode(PINO_LED, OUTPUT);
  digitalWrite(PINO_LED, LOW);
  
  // Conecta ao WiFi
  conectarWiFi();
  
  // Configura servidor MQTT
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setCallback(callbackMQTT);
  
  // Conecta ao broker MQTT
  conectarMQTT();
}

// =================================================================
// LOOP - Execução contínua
// =================================================================
void loop() {
  // Reconecta ao MQTT se necessário
  if (!mqttClient.connected()) {
    conectarMQTT();
  }
  
  // Processa mensagens MQTT recebidas
  mqttClient.loop();
  
  // Publica temperatura periodicamente
  unsigned long agora = millis();
  if (agora - ultimaPublicacao >= INTERVALO_PUBLICACAO) {
    ultimaPublicacao = agora;
    publicarTemperatura();
  }
}
