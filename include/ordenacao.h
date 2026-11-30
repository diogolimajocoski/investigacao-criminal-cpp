#ifndef ORDENACAO_H
#define ORDENACAO_H

#include "modelos.h"

MetricasOrdenacao insertionSortPessoas(Pessoa* pessoas, int qtd, CriterioOrdenacaoPessoa criterio);
MetricasOrdenacao mergeSortPessoas(Pessoa* pessoas, int qtd, CriterioOrdenacaoPessoa criterio);

MetricasOrdenacao insertionSortOcorrencias(Ocorrencia* ocorrencias, int qtd, CriterioOrdenacaoOcorrencia criterio);
MetricasOrdenacao mergeSortOcorrencias(Ocorrencia* ocorrencias, int qtd, CriterioOrdenacaoOcorrencia criterio);

void ordenarPessoasMenu(BaseDados& base);
void ordenarOcorrenciasMenu(BaseDados& base);

#endif
