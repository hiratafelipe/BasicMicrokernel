#include "block.h"
#include "string.h"

/*
 * Este array representa o nosso disco virtual.
 *
 * Primeiro índice: número do bloco.
 * Segundo índice: posição do byte dentro do bloco.
 *
 * Exemplo:
 * virtual_disk[0] = primeiro bloco.
 * virtual_disk[1] = segundo bloco.
 */
static uint8_t virtual_disk[BLOCK_COUNT][BLOCK_SIZE];

/* Zera todos os blocos do disco virtual. */
void block_init(void)
{
    memset(virtual_disk, 0, sizeof(virtual_disk));
}

/* Grava dados em um bloco do disco virtual. */
int block_write(uint32_t block_number, const void *buffer, uint32_t size)
{
    /* Não existe bloco com número fora do limite. */
    if (block_number >= BLOCK_COUNT)
    {
        return -1;
    }

    /* Não podemos gravar mais que o tamanho de um bloco. */
    if (size > BLOCK_SIZE)
    {
        return -1;
    }

    /* Não podemos usar um buffer inexistente. */
    if (buffer == 0)
    {
        return -1;
    }

    /*
     * Antes de gravar, limpamos o bloco inteiro.
     * Assim, bytes de uma escrita anterior não permanecem nele.
     */
    memset(virtual_disk[block_number], 0, BLOCK_SIZE);

    const uint8_t *source = (const uint8_t *)buffer;

    /* Copia byte por byte para o bloco escolhido. */
    for (uint32_t i = 0; i < size; i++)
    {
        virtual_disk[block_number][i] = source[i];
    }

    return 0;
}

/* Lê dados de um bloco do disco virtual. */
int block_read(uint32_t block_number, void *buffer, uint32_t size)
{
    /* Valida o número do bloco. */
    if (block_number >= BLOCK_COUNT)
    {
        return -1;
    }

    /* Não podemos ler mais do que existe no bloco. */
    if (size > BLOCK_SIZE)
    {
        return -1;
    }

    /* Não podemos copiar dados para um buffer inexistente. */
    if (buffer == 0)
    {
        return -1;
    }

    uint8_t *destination = (uint8_t *)buffer;

    /* Copia byte por byte do bloco para o buffer informado. */
    for (uint32_t i = 0; i < size; i++)
    {
        destination[i] = virtual_disk[block_number][i];
    }

    return 0;
}