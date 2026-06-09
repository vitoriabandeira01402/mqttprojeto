# Simulação IoT com ESP32 e MQTT

## Descrição

Projeto de simulação IoT utilizando ESP32 na plataforma **Wokwi**, demonstrando comunicação MQTT para:
- Publicação de dados de sensor de temperatura
- Recebimento de comandos para controle de LED

## Arquitetura

```
┌─────────────┐        ┌──────────────────┐        ┌─────────────┐
│   ESP32     │◄──────►│  Broker MQTT     │◄──────►│  Cliente     │
│  (Wokwi)   │        │ (HiveMQ público) │        │  Externo     │
└─────────────┘        └──────────────────┘        └─────────────┘
     │                         │
     ├─ Publica:               │
     │  casa/sala/temperatura  │
     │                         │
     └─ Assina:                │
        casa/sala/led          │
```

## Tópicos MQTT

| Tópico | Direção | Descrição |
|--------|---------|-----------|
| `casa/sala/temperatura` | ESP32 → Broker | Publica valor de temperatura a cada 5s |
| `casa/sala/led` | Broker → ESP32 | Recebe comandos "ON" ou "OFF" |

## Componentes do Circuito

- **ESP32 DevKit C V4** — Microcontrolador principal
- **LED Verde** — Conectado ao GPIO 2 (com resistor de 220Ω)
- **Sensor NTC** — Sensor de temperatura conectado ao GPIO 34

## Como Executar no Wokwi

1. Acesse [https://wokwi.com](https://wokwi.com)
2. Crie um novo projeto ESP32
3. Copie o conteúdo de `mqtt_esp32.ino` para o editor de código
4. Copie o conteúdo de `diagram.json` para o editor de diagrama (aba "diagram.json")
5. Clique em **Start Simulation**
6. Observe no Monitor Serial as mensagens de conexão e publicação

## Como Testar o Controle do LED

### Opção 1: Cliente MQTT Online
1. Acesse [http://www.hivemq.com/demos/websocket-client/](http://www.hivemq.com/demos/websocket-client/)
2. Clique em **Connect**
3. Para **assinar** a temperatura:
   - Subscribe no tópico: `casa/sala/temperatura`
4. Para **controlar** o LED:
   - Publique no tópico: `casa/sala/led`
   - Mensagem: `ON` (liga) ou `OFF` (desliga)

### Opção 2: Mosquitto CLI
```bash
# Assinar temperatura
mosquitto_sub -h broker.hivemq.com -t "casa/sala/temperatura"

# Ligar LED
mosquitto_pub -h broker.hivemq.com -t "casa/sala/led" -m "ON"

# Desligar LED
mosquitto_pub -h broker.hivemq.com -t "casa/sala/led" -m "OFF"
```

## Estrutura do Projeto

```
mqtt/
├── mqtt_esp32.ino    # Código principal do ESP32
├── diagram.json      # Diagrama do circuito (Wokwi)
├── wokwi.toml        # Configuração do Wokwi
└── README.md         # Documentação
```

## Bibliotecas Utilizadas

- **WiFi.h** — Conexão WiFi (nativa do ESP32)
- **PubSubClient** — Cliente MQTT para Arduino/ESP32

## Requisitos Atendidos

- [x] Microcontrolador ESP32 na plataforma Wokwi
- [x] Simulação de envio de dado de sensor (temperatura)
- [x] Publicação em tópico MQTT (`casa/sala/temperatura`)
- [x] Assinatura de tópico para comando externo (`casa/sala/led`)
- [x] Controle de LED via comando MQTT (ON/OFF)
- [x] Linguagem C/C++ (Arduino)
- [x] Biblioteca MQTT (PubSubClient)
- [x] Código comentado e estruturado
- [x] Tópicos claros e organizados
