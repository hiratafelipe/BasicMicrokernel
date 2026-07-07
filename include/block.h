#pragma once

#include <stdint.h>

/* Cada bloco do nosso disco terá 256 bytes. */
#define BLOCK_SIZE 256U

/* Nosso disco virtual terá 128 blocos. */
#define BLOCK_COUNT 128U

/* Inicializa o disco virtual zerando todos os blocos. */
void block_init(void);

/*
 * Grava dados em um bloco.
 *
 * block_number: número do bloco que receberá os dados.
 * buffer: dados que serão gravados.
 * size: quantidade de bytes que será gravada.
 *
 * Retorna 0 em caso de sucesso e -1 em caso de erro.
 */
int block_write(uint32_t block_number, const void *buffer, uint32_t size);

/*
 * Lê dados de um bloco.
 *
 * block_number: número do bloco que será lido.
 * buffer: local onde os dados lidos serão colocados.
 * size: quantidade de bytes que será lida.
 *
 * Retorna 0 em caso de sucesso e -1 em caso de erro.
 */
int block_read(uint32_t block_number, void *buffer, uint32_t size);