#include "recursao.h"
#include "cadastros.h"
#include "consultas.h"

#include <iostream>

using namespace std;

// 1. Recursao em rede: soma a relevancia da evidencia atual e das relacionadas (com protecao de ciclo)
int calcularRelevanciaRedeRecursivo(
    const Evidencia* evidencias,
    int qtdEvidencias,
    int indiceAtual,
    bool* visitados,
    int& totalNosVisitados
) {
    if (indiceAtual < 0 || indiceAtual >= qtdEvidencias || visitados[indiceAtual]) {
        return 0;
    }

    visitados[indiceAtual] = true;
    totalNosVisitados++;

    int soma = evidencias[indiceAtual].relevancia;

    for (int i = 0; i < evidencias[indiceAtual].qtdRelacionadas; i++) {
        int idRel = evidencias[indiceAtual].relacionadas[i];
        int idxRel = buscarEvidenciaSequencial(evidencias, qtdEvidencias, idRel);
        if (idxRel != -1 && !visitados[idxRel]) {
            soma += calcularRelevanciaRedeRecursivo(evidencias, qtdEvidencias, idxRel, visitados, totalNosVisitados);
        }
    }

    return soma;
}

int analisarRelevanciaTotalOcorrencia(const BaseDados& base, int idOcorrencia, int& totalEvidenciasNaRede) {
    totalEvidenciasNaRede = 0;
    if (base.qtdEvidencias == 0) return 0;

    bool* visitados = new bool[base.qtdEvidencias];
    for (int i = 0; i < base.qtdEvidencias; i++) {
        visitados[i] = false;
    }

    int relevanciaTotal = 0;
    for (int i = 0; i < base.qtdEvidencias; i++) {
        if (base.evidencias[i].idOcorrencia == idOcorrencia && !visitados[i]) {
            relevanciaTotal += calcularRelevanciaRedeRecursivo(
                base.evidencias, base.qtdEvidencias, i, visitados, totalEvidenciasNaRede
            );
        }
    }

    delete[] visitados;
    return relevanciaTotal;
}

// 2. Conta recursivamente quantas evidencias diretas a ocorrencia possui
int contarEvidenciasOcorrenciaRecursivo(const Evidencia* evidencias, int qtdEvidencias, int idOcorrencia, int indiceAtual) {
    if (indiceAtual >= qtdEvidencias) return 0;

    int somaResto = contarEvidenciasOcorrenciaRecursivo(evidencias, qtdEvidencias, idOcorrencia, indiceAtual + 1);
    if (evidencias[indiceAtual].idOcorrencia == idOcorrencia) {
        return 1 + somaResto;
    }
    return somaResto;
}

// 3. Encontra recursivamente o indice da evidencia de maior relevancia da ocorrencia
int encontrarMaiorRelevanciaRecursivo(const Evidencia* evidencias, int qtdEvidencias, int idOcorrencia, int indiceAtual) {
    if (indiceAtual >= qtdEvidencias) return -1;

    int melhorDoResto = encontrarMaiorRelevanciaRecursivo(evidencias, qtdEvidencias, idOcorrencia, indiceAtual + 1);

    if (evidencias[indiceAtual].idOcorrencia != idOcorrencia) {
        return melhorDoResto;
    }

    if (melhorDoResto == -1 || evidencias[indiceAtual].relevancia >= evidencias[melhorDoResto].relevancia) {
        return indiceAtual;
    }
    return melhorDoResto;
}

// 4. Soma recursivamente a relevancia direta das evidencias da ocorrencia
int somarRelevanciaDiretaRecursivo(const Evidencia* evidencias, int qtdEvidencias, int idOcorrencia, int indiceAtual) {
    if (indiceAtual >= qtdEvidencias) return 0;

    int somaResto = somarRelevanciaDiretaRecursivo(evidencias, qtdEvidencias, idOcorrencia, indiceAtual + 1);
    if (evidencias[indiceAtual].idOcorrencia == idOcorrencia) {
        return evidencias[indiceAtual].relevancia + somaResto;
    }
    return somaResto;
}

// Menu interativo de analise recursiva
void analisarOcorrenciaMenu(const BaseDados& base) {
    cout << "\n--- ANALISAR OCORRENCIA (RECURSAO) ---" << endl;
    if (base.qtdOcorrencias == 0) {
        cout << "[AVISO] Nenhuma ocorrencia cadastrada." << endl;
        return;
    }

    int idOc = lerInteiroSeguro("Digite o ID da ocorrencia para analise: ");
    int idxOc = buscarOcorrenciaSequencial(base.ocorrencias, base.qtdOcorrencias, idOc);
    if (idxOc == -1) {
        cout << "[ERRO] Ocorrencia " << idOc << " nao encontrada." << endl;
        return;
    }

    cout << "\nOcorrencia analisada:" << endl;
    exibirOcorrencia(base.ocorrencias[idxOc]);

    int qtdDiretas = contarEvidenciasOcorrenciaRecursivo(base.evidencias, base.qtdEvidencias, idOc, 0);
    if (qtdDiretas == 0) {
        cout << "[AVISO] Esta ocorrencia nao possui evidencias para analisar." << endl;
        return;
    }

    int relevanciaDireta = somarRelevanciaDiretaRecursivo(base.evidencias, base.qtdEvidencias, idOc, 0);
    int idxMaior = encontrarMaiorRelevanciaRecursivo(base.evidencias, base.qtdEvidencias, idOc, 0);

    int totalNaRede = 0;
    int relevanciaRede = analisarRelevanciaTotalOcorrencia(base, idOc, totalNaRede);

    cout << "\n=== RESULTADO DA ANALISE RECURSIVA ===" << endl;
    cout << "Evidencias diretas da ocorrencia:      " << qtdDiretas << endl;
    cout << "Soma da relevancia direta:             " << relevanciaDireta << endl;
    cout << "Total de evidencias na rede vinculada: " << totalNaRede << endl;
    cout << "Relevancia total (diretas + rede):     " << relevanciaRede << endl;

    cout << "\nEvidencia de maior relevancia:" << endl;
    exibirEvidencia(base.evidencias[idxMaior]);
}
