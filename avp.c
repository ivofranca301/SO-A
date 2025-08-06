/*
** file: avp.c
**
** UC: 21111 - Sistemas Operativos
** e-folio A 2024-25
** Árvore de processos
** Versão template
**
** Utilização: ./avp
** Compilar:   gcc -Wall -std=c99 -o avp avp.c
**
** Aluno: 2303652 - Ivo França
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

// Indicar nº aluno para definir o problema que lhe foi atribuído
#define NUMALUNO 2303652

//------------------------------------------------------------------------------
// problema 0: árvore A(B,C,D) C(E)
//------------------------------------------------------------------------------
void prob0()
{
    pid_t pid_b, pid_c, pid_d, pid_e;

    // Imprime a mensagem inicial do problema
    printf("Problema 0\n");
    fflush(stdout);

    // Processo A
    printf("Processo A: PID=%5d  PPID=%5d\n", getpid(), getppid());
    fflush(stdout);

    // Cria o processo B
    pid_b = fork();
    if (pid_b < 0) {
        perror("Erro ao criar processo B");
        exit(1);
    } 
    else if (pid_b == 0) {
        // Processo B
        printf("Processo B: PID=%5d  PPID=%5d\n", getpid(), getppid());
        fflush(stdout);
        exit(0);
    }

    // Cria o processo C
    pid_c = fork();
    if (pid_c < 0) {
        perror("Erro ao criar processo C");
        exit(1);
    } 
    else if (pid_c == 0) {
        // Processo C
        printf("Processo C: PID=%5d  PPID=%5d\n", getpid(), getppid());
        fflush(stdout);

        // Cria o processo E (filho de C)
        pid_e = fork();
        if (pid_e < 0) {
            perror("Erro ao criar processo E");
            exit(1);
        } 
        else if (pid_e == 0) {
            // Processo E
            printf("Processo E: PID=%5d  PPID=%5d\n", getpid(), getppid());
            fflush(stdout);
            exit(0);
        }

        // C espera o término de E
        wait(NULL);
        exit(0);
    }

    // Cria o processo D
    pid_d = fork();
    if (pid_d < 0) {
        perror("Erro ao criar processo D");
        exit(1);
    } 
    else if (pid_d == 0) {
        // Processo D
        printf("Processo D: PID=%5d  PPID=%5d\n", getpid(), getppid());
        fflush(stdout);
        exit(0);
    }

    // A espera B, C e D
    wait(NULL); // B
    wait(NULL); // C
    wait(NULL); // D
}

//------------------------------------------------------------------------------
// problema 1: árvore A(B,C,D) D(E)
//------------------------------------------------------------------------------
void prob1()
{
    // Código para o problema 1 (Nº ímpar) não implementado,
    // pois meu número de aluno é par (2303652).
}

//------------------------------------------------------------------------------
// Função principal
//------------------------------------------------------------------------------
int main(int argc, char *argv[])
{
    int prob = NUMALUNO % 2;

    if (prob == 0)
        prob0();  // Aluno com nº par
    else
        prob1();  // Aluno com nº ímpar

    return 0;
}
// EOF