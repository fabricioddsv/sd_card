/*
 * Exemplo de uso do Raspberry Pi Pico com SDK em C
 * para criar e escrever em um arquivo .txt em um cartão SD via SPI.
 * Baseado no trabalho de Carlk3.
 */

#include <stdio.h>
#include "pico/stdlib.h" // Biblioteca padrão do Pico SDK
#include "ff.h"          // Biblioteca principal do FatFs para manipulação de arquivos
#include "sd_card.h"     // Driver de baixo nível para o cartão SD

const char* FRESULT_str(FRESULT fr);

// Função principal
int main() {
    // Inicializa a comunicação serial para que possamos ver as mensagens no terminal
    stdio_init_all();

    // Uma pequena pausa para dar tempo de conectar o terminal serial
    sleep_ms(5000);
    printf("Iniciando o programa de teste do cartão SD...\n");

    // Inicializa o driver do cartão SD. Se falhar, o cartão pode estar
    // mal conectado ou com defeito.
    if (!sd_init_driver()) {
        printf("ERRO: Falha ao inicializar o driver do cartão SD.\n");
        while (true); // Trava a execução
    }

    // Declara o objeto do sistema de arquivos (filesystem)
    FATFS fs;
    // Declara o objeto de arquivo
    FIL fil;
    // Variável para armazenar o resultado das operações FatFs
    FRESULT fr;

    // Monta o sistema de arquivos do cartão SD.
    // O "0:" representa o drive lógico. O "1" força a montagem imediata.
    fr = f_mount(&fs, "0:", 1);
    if (fr != FR_OK) {
        printf("ERRO: Falha ao montar o cartão SD (%s)\n", FRESULT_str(fr));
        while (true);
    }
    printf("Cartão SD montado com sucesso.\n");

    // Define o nome do arquivo que queremos criar
    const char *nome_arquivo = "log_pico.txt";

    // Abre o arquivo. Se não existir, ele será criado (FA_CREATE_ALWAYS).
    // Se já existir, seu conteúdo será apagado.
    // FA_WRITE permite a escrita no arquivo.
    fr = f_open(&fil, nome_arquivo, FA_WRITE | FA_CREATE_ALWAYS);
    if (fr != FR_OK) {
        printf("ERRO: Falha ao abrir/criar o arquivo '%s' (%s)\n", nome_arquivo, FRESULT_str(fr));
        f_unmount("0:");
        while (true);
    }

    printf("Arquivo '%s' aberto com sucesso. Escrevendo dados...\n", nome_arquivo);

    // Escreve uma string no arquivo. f_printf é similar ao printf padrão.
    int bytes_escritos = f_printf(&fil, "Olá, mundo do Pico SDK!\n");
    if (bytes_escritos < 0) {
        printf("ERRO: Falha ao escrever no arquivo.\n");
    } else {
        f_printf(&fil, "Este é um arquivo de texto gerado pelo Raspberry Pi Pico.\n");
        f_printf(&fil, "Temperatura: 27.5 C\ntbeste teste farício\n");
        printf("Dados escritos no arquivo.\n");
    }

    // Fecha o arquivo. Isso é MUITO IMPORTANTE para garantir que todos os
    // dados sejam salvos corretamente no cartão.
    fr = f_close(&fil);
    if (fr != FR_OK) {
        printf("ERRO: Falha ao fechar o arquivo (%s)\n", FRESULT_str(fr));
    } else {
        printf("Arquivo fechado com sucesso.\n");
    }

    // Desmonta o sistema de arquivos (boa prática)
    f_unmount("0:");
    printf("Operação finalizada.\n");

    // Loop infinito para manter o Pico em execução
    while (true) {
        sleep_ms(1000);
    }

    return 0;
}