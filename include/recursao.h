#ifndef RECURSAO_H
#define RECURSAO_H

#include "modelos.h"

int calcularRelevanciaRedeRecursivo(const Evidencia* evidencias, int qtdEvidencias, int indiceAtual, bool* visitados, int& totalNosVisitados);
int analisarRelevanciaTotalOcorrencia(const BaseDados& base, int idOcorrencia, int& totalEvidenciasNaRede);

int contarEvidenciasOcorrenciaRecursivo(const Evidencia* evidencias, int qtdEvidencias, int idOcorrencia, int indiceAtual);
int encontrarMaiorRelevanciaRecursivo(const Evidencia* evidencias, int qtdEvidencias, int idOcorrencia, int indiceAtual);
int somarRelevanciaDiretaRecursivo(const Evidencia* evidencias, int qtdEvidencias, int idOcorrencia, int indiceAtual);

void analisarOcorrenciaMenu(const BaseDados& base);

#endif
