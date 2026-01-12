/**
 * @file Config.h
 * @version 1.0
 * @date 2026-01-12
 * @brief Arquivo de configuração de hardware e parâmetros globais.
 *
 * Este arquivo isola as dependências de hardware do código lógico.
 * Aqui definimos quais pinos do ESP32 estão conectados ao módulo R200,
 * a velocidade de comunicação e as constantes fixas do protocolo.
 *
 * @note Se você mudar a pinagem, altere apenas este arquivo.
 */

#ifndef CONFIG_HLS
#define CONFIG_H

#include <Arduino.h>

/**
 * @defgroup HardwarePins Definições de Pinos do ESP32
 * @brief Mapeamento físico dos pinos para a UART2.
 * @{
 */

/**
 * @brief Pino RX do ESP32 (Conecta ao TX do R200).
 * Usamos a GPIO 16 (RX2 Padrão).
 */
#define R200_RX_PIN 16

/**
 * @brief Pino TX do ESP32 (Conecta ao RX do R200).
 * Usamos a GPIO 17 (TX2 Padrão).
 */
#define R200_TX_PIN 17

/** @} */ // Fim do grupo HardwarePins

/**
 * @defgroup ProtocolConstants Constantes do Protocolo R200
 * @brief Valores fixos definidos no Datasheet V2.3.3.
 * @{
 */

/** @brief Baudrate padrão de fábrica do módulo R200. */
#define R200_BAUDRATE 115200

/** @brief Byte de Cabeçalho (Start of Frame). Indica início de pacote. */
#define FRAME_HEAD 0xAA

/** @brief Byte de Rodapé (End of Frame). Indica fim de pacote. */
#define FRAME_END 0xDD

/** @} */ // Fim do grupo ProtocolConstants

#endif // CONFIG_H