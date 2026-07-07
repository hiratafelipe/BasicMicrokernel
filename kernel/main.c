#include "task.h"
#include "scheduler.h"
#include "memory.h"
#include "uart.h"
#include "block.h"

extern void uart_print(const char*);

/*   Tasks   */

void task1()
{
    while (1)
    {
        uart_print("Task 1 running\n");

        uart_print("Memory used: ");
        uart_print_uint(memory_used());
        uart_print(" bytes\n");

        uart_print("Memory free: ");
        uart_print_uint(memory_free());
        uart_print(" bytes\n\n");

        yield();
    }
}

void task2()
{
    while (1)
    {
        uart_print("Task 2 running\n");

        uart_print("Memory used: ");
        uart_print_uint(memory_used());
        uart_print(" bytes\n");

        uart_print("Memory free: ");
        uart_print_uint(memory_free());
        uart_print(" bytes\n\n");

        yield();
    }
}

/* Teste temporário do nosso disco virtual. */
static void test_block_driver(void)
{
    const char message[] = "Bloco virtual funcionando!";
    char buffer[BLOCK_SIZE];

    /* Grava a mensagem no bloco 5. */
    if (block_write(5, message, sizeof(message)) != 0)
    {
        uart_print("[BLOCK] Erro ao gravar no bloco.\n");
        return;
    }

    /* Lê o bloco 5 e coloca seu conteúdo no buffer. */
    if (block_read(5, buffer, BLOCK_SIZE) != 0)
    {
        uart_print("[BLOCK] Erro ao ler o bloco.\n");
        return;
    }

    uart_print("[BLOCK] Leitura: ");
    uart_print(buffer);
    uart_print("\n");
}

/*   Kernel   */

void kernel_main()
{
    memory_init();
    block_init();

    uart_print("\n=== Kernel ===\n");

    test_block_driver();

    /*
     * Pausa aqui só para enxergarmos o resultado
     * do driver de blocos sem as tasks inundarem o terminal.
     */
    while (1);
}