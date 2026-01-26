/**
 * @file main.cpp
 * @version 1.0
 * @author Seu Nome/Empresa
 * @date 2026-01-12
 * @brief Programa principal para teste de leitura RFID com ESP32 e R200.
 *
 * Este arquivo contém a lógica de aplicação (Business Logic). Ele inicializa
 * o sistema e agenda a leitura de tags periodicamente. Quando uma tag é detectada,
 * o resultado é exibido no monitor serial com uma análise básica de qualidade de sinal.
 */

#include <Arduino.h>
#include "Config.h"
#include "R200.h"

/**
 * @brief Instância global do driver R200.
 * Utiliza a Serial2 do ESP32 (definida no Config.h) para comunicação.
 */
R200Driver rfid(Serial2);

/**
 * @brief Variável para controle de tempo (Non-blocking delay).
 * Armazena o momento (em ms) da última solicitação de leitura.
 */
unsigned long lastPollTime = 0;

/**
 * @brief Configuração inicial do microcontrolador.
 *
 * 1. Inicializa a Serial de Debug (USB).
 * 2. Inicializa o driver RFID.
 * 3. Envia um comando de teste (Hardware Version) para validar a conexão.
 */
void setup()
{
    // Inicializa comunicação com o PC
    Serial.begin(115200);
    while (!Serial)
    {
        delay(10);
    } // Aguarda USB nativa (em alguns ESPs)

    Serial.println("\n--- Iniciando Sistema de Teste R200 RFID ---");
    Serial.println("Inicializando UART R200...");

    // Inicializa o módulo
    rfid.begin();

    // Health Check: Pede versão para ver se o LED TX do ESP pisca e se há resposta
    Serial.println("Solicitando versão de firmware...");
    rfid.getHardwareVersion();
}

/**
 * @brief Loop principal do programa.
 *
 * Executa duas tarefas principais:
 * 1. Agendamento: Envia comando de leitura a cada 100ms.
 * 2. Processamento: Verifica buffer da serial continuamente.
 */
void loop()
{

    // --- DEBUG DE HARDWARE ---
    // Isso vai imprimir qualquer byte que chegar, ignorando o protocolo.
    if (Serial2.available())
    {
        Serial.print("R200 diz: ");
        while (Serial2.available())
        {
            Serial.print(Serial2.read(), HEX);
            Serial.print(" ");
        }
        Serial.println();
    }
    // -------------------------

    // --- 1. Agendamento de Leitura ---
    // Utiliza millis() para não bloquear o processador com delay()
    if (millis() - lastPollTime > 100)
    {
        rfid.singlePoll();
        lastPollTime = millis();
    }

    // --- 2. Processamento de Respostas ---
    R200Tag tagLida;

    // A função processIncomingData retorna true apenas se um pacote completo for decodificado
    if (rfid.processIncomingData(tagLida))
    {

        Serial.println("-----------------------------");
        Serial.print("TAG DETECTADA | EPC: ");
        Serial.println(tagLida.epc);

        Serial.print("RSSI (Raw): 0x");
        Serial.print(tagLida.rssi, HEX);

        // Análise simples baseada na experiência com o módulo R200
        // RSSI é um valor relativo. No R200, valores próximos de 0x00 são ruído,
        // valores acima de 0x90 são excelentes.
        Serial.print(" -> Qualidade: ");

        if (tagLida.rssi > 0xA0)
        {
            Serial.println("Excelente (Muito Perto)");
        }
        else if (tagLida.rssi > 0x70)
        {
            Serial.println("Boa");
        }
        else
        {
            Serial.println("Fraca (Longe ou Interferência)");
        }
    }
}