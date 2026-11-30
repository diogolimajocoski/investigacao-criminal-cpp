#ifndef CONSULTAS_H
#define CONSULTAS_H

#include "modelos.h"

int buscarPessoaSequencial(const Pessoa pessoas[], int qtd, int idAlvo);
int buscarPessoaSequencial(const Pessoa pessoas[], int qtd, int idAlvo, int& comparacoes);

int buscarOcorrenciaSequencial(const Ocorrencia ocorrencias[], int qtd, int idAlvo);
int buscarOcorrenciaSequencial(const Ocorrencia ocorrencias[], int qtd, int idAlvo, int& comparacoes);

int buscarEvidenciaSequencial(const Evidencia evidencias[], int qtd, int idAlvo);

int buscarPessoaBinaria(const Pessoa pessoas[], int qtd, int idAlvo, int& comparacoes);
int buscarOcorrenciaBinaria(const Ocorrencia ocorrencias[], int qtd, int idAlvo, int& comparacoes);

void exibirPessoa(const Pessoa& p);
void exibirOcorrencia(const Ocorrencia& o);
void exibirEvidencia(const Evidencia& e);
const char* nomeGravidade(int gravidade);

void consultarPessoaMenu(const BaseDados& base);
void consultarOcorrenciaMenu(const BaseDados& base);
void buscarOcorrenciasMultiCriterio(const BaseDados& base);
void listarEvidenciasDeOcorrencia(const BaseDados& base);
void exibirResumoBase(const BaseDados& base);

#endif
