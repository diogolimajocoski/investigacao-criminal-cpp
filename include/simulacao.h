#ifndef SIMULACAO_H
#define SIMULACAO_H

#include "modelos.h"

void gerarDadosSimulados(BaseDados& base, int qtdPessoas, int qtdOcorrencias, int qtdEvidencias, int semente = 42);
void gerarVetorOcorrenciasTeste(Ocorrencia* destino, int qtd, int semente);

void menuGeradorSimulacao(BaseDados& base);
void executarRelatorioDesempenho();

#endif
