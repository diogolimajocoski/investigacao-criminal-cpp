#include "ordenacao.h"
#include "cadastros.h"
#include "consultas.h"

#include <iostream>
#include <ctime>

using namespace std;

// Compara dois textos em ordem alfabetica
int compararTexto(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return a[i] - b[i];
        }
        i++;
    }
    return a[i] - b[i];
}

// --- COMPARADORES ---

bool pessoaMenorOuIgual(const Pessoa& a, const Pessoa& b, CriterioOrdenacaoPessoa criterio) {
    if (criterio == PESSOA_ORDENADA_NOME) {
        int cmp = compararTexto(a.nome, b.nome);
        if (cmp != 0) return cmp < 0;
    }
    return a.id <= b.id;
}

bool ocorrenciaMenorOuIgual(const Ocorrencia& a, const Ocorrencia& b, CriterioOrdenacaoOcorrencia criterio) {
    if (criterio == OCORRENCIA_ORDENADA_GRAVIDADE && a.gravidade != b.gravidade) {
        return a.gravidade < b.gravidade;
    }
    if (criterio == OCORRENCIA_ORDENADA_ANO && a.ano != b.ano) {
        return a.ano < b.ano;
    }
    if (criterio == OCORRENCIA_ORDENADA_TIPO) {
        int cmp = compararTexto(a.tipo, b.tipo);
        if (cmp != 0) return cmp < 0;
    }
    return a.id <= b.id;
}

// --- INSERTION SORT ---

MetricasOrdenacao insertionSortPessoas(Pessoa* pessoas, int qtd, CriterioOrdenacaoPessoa criterio) {
    MetricasOrdenacao m = {0, 0, 0.0};
    clock_t inicio = clock();

    for (int i = 1; i < qtd; i++) {
        Pessoa chave = pessoas[i];
        m.movimentacoes++;
        int j = i - 1;

        while (j >= 0) {
            m.comparacoes++;
            if (!pessoaMenorOuIgual(pessoas[j], chave, criterio)) {
                pessoas[j + 1] = pessoas[j];
                m.movimentacoes++;
                j--;
            } else {
                break;
            }
        }
        pessoas[j + 1] = chave;
        m.movimentacoes++;
    }

    clock_t fim = clock();
    m.tempoMs = (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
    return m;
}

MetricasOrdenacao insertionSortOcorrencias(Ocorrencia* ocorrencias, int qtd, CriterioOrdenacaoOcorrencia criterio) {
    MetricasOrdenacao m = {0, 0, 0.0};
    clock_t inicio = clock();

    for (int i = 1; i < qtd; i++) {
        Ocorrencia chave = ocorrencias[i];
        m.movimentacoes++;
        int j = i - 1;

        while (j >= 0) {
            m.comparacoes++;
            if (!ocorrenciaMenorOuIgual(ocorrencias[j], chave, criterio)) {
                ocorrencias[j + 1] = ocorrencias[j];
                m.movimentacoes++;
                j--;
            } else {
                break;
            }
        }
        ocorrencias[j + 1] = chave;
        m.movimentacoes++;
    }

    clock_t fim = clock();
    m.tempoMs = (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
    return m;
}

// --- MERGE SORT ---

void intercalarPessoas(Pessoa* vetor, Pessoa* aux, int inicio, int meio, int fim, CriterioOrdenacaoPessoa criterio, MetricasOrdenacao& m) {
    int i = inicio, j = meio + 1, k = inicio;

    while (i <= meio && j <= fim) {
        m.comparacoes++;
        if (pessoaMenorOuIgual(vetor[i], vetor[j], criterio)) {
            aux[k++] = vetor[i++];
        } else {
            aux[k++] = vetor[j++];
        }
        m.movimentacoes++;
    }
    while (i <= meio) {
        aux[k++] = vetor[i++];
        m.movimentacoes++;
    }
    while (j <= fim) {
        aux[k++] = vetor[j++];
        m.movimentacoes++;
    }

    for (int idx = inicio; idx <= fim; idx++) {
        vetor[idx] = aux[idx];
        m.movimentacoes++;
    }
}

void mergeSortPessoasRec(Pessoa* vetor, Pessoa* aux, int inicio, int fim, CriterioOrdenacaoPessoa criterio, MetricasOrdenacao& m) {
    if (inicio >= fim) return;
    int meio = inicio + (fim - inicio) / 2;
    mergeSortPessoasRec(vetor, aux, inicio, meio, criterio, m);
    mergeSortPessoasRec(vetor, aux, meio + 1, fim, criterio, m);
    intercalarPessoas(vetor, aux, inicio, meio, fim, criterio, m);
}

MetricasOrdenacao mergeSortPessoas(Pessoa* pessoas, int qtd, CriterioOrdenacaoPessoa criterio) {
    MetricasOrdenacao m = {0, 0, 0.0};
    if (qtd <= 1) return m;

    Pessoa* aux = new Pessoa[qtd];
    clock_t inicio = clock();
    mergeSortPessoasRec(pessoas, aux, 0, qtd - 1, criterio, m);
    clock_t fim = clock();
    delete[] aux;

    m.tempoMs = (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
    return m;
}

void intercalarOcorrencias(Ocorrencia* vetor, Ocorrencia* aux, int inicio, int meio, int fim, CriterioOrdenacaoOcorrencia criterio, MetricasOrdenacao& m) {
    int i = inicio, j = meio + 1, k = inicio;

    while (i <= meio && j <= fim) {
        m.comparacoes++;
        if (ocorrenciaMenorOuIgual(vetor[i], vetor[j], criterio)) {
            aux[k++] = vetor[i++];
        } else {
            aux[k++] = vetor[j++];
        }
        m.movimentacoes++;
    }
    while (i <= meio) {
        aux[k++] = vetor[i++];
        m.movimentacoes++;
    }
    while (j <= fim) {
        aux[k++] = vetor[j++];
        m.movimentacoes++;
    }

    for (int idx = inicio; idx <= fim; idx++) {
        vetor[idx] = aux[idx];
        m.movimentacoes++;
    }
}

void mergeSortOcorrenciasRec(Ocorrencia* vetor, Ocorrencia* aux, int inicio, int fim, CriterioOrdenacaoOcorrencia criterio, MetricasOrdenacao& m) {
    if (inicio >= fim) return;
    int meio = inicio + (fim - inicio) / 2;
    mergeSortOcorrenciasRec(vetor, aux, inicio, meio, criterio, m);
    mergeSortOcorrenciasRec(vetor, aux, meio + 1, fim, criterio, m);
    intercalarOcorrencias(vetor, aux, inicio, meio, fim, criterio, m);
}

MetricasOrdenacao mergeSortOcorrencias(Ocorrencia* ocorrencias, int qtd, CriterioOrdenacaoOcorrencia criterio) {
    MetricasOrdenacao m = {0, 0, 0.0};
    if (qtd <= 1) return m;

    Ocorrencia* aux = new Ocorrencia[qtd];
    clock_t inicio = clock();
    mergeSortOcorrenciasRec(ocorrencias, aux, 0, qtd - 1, criterio, m);
    clock_t fim = clock();
    delete[] aux;

    m.tempoMs = (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
    return m;
}

// --- MENUS DE ORDENACAO ---

void ordenarPessoasMenu(BaseDados& base) {
    cout << "\n--- ORDENAR PESSOAS ---" << endl;
    if (base.qtdPessoas == 0) {
        cout << "[AVISO] Nenhuma pessoa cadastrada." << endl;
        return;
    }

    cout << "1 - Insertion Sort" << endl;
    cout << "2 - Merge Sort" << endl;
    int alg = lerInteiroNoIntervalo("Algoritmo: ", 1, 2);

    cout << "1 - Ordenar por ID" << endl;
    cout << "2 - Ordenar por Nome" << endl;
    int opCrit = lerInteiroNoIntervalo("Criterio: ", 1, 2);

    CriterioOrdenacaoPessoa crit = PESSOA_ORDENADA_ID;
    if (opCrit == 2) crit = PESSOA_ORDENADA_NOME;

    MetricasOrdenacao m;
    if (alg == ALG_INSERTION_SORT) {
        m = insertionSortPessoas(base.pessoas, base.qtdPessoas, crit);
    } else {
        m = mergeSortPessoas(base.pessoas, base.qtdPessoas, crit);
    }

    base.estadoOrdenacaoPessoas = crit;

    cout << "\n[OK] Pessoas ordenadas com sucesso!" << endl;
    cout << "Registros:     " << base.qtdPessoas << endl;
    cout << "Comparacoes:   " << m.comparacoes << endl;
    cout << "Movimentacoes: " << m.movimentacoes << endl;
    cout << "Tempo (ms):    " << m.tempoMs << endl;

    int amostra = base.qtdPessoas;
    if (amostra > 5) amostra = 5;

    cout << "\nPrimeiros " << amostra << " registros:" << endl;
    for (int i = 0; i < amostra; i++) {
        exibirPessoa(base.pessoas[i]);
    }
}

void ordenarOcorrenciasMenu(BaseDados& base) {
    cout << "\n--- ORDENAR OCORRENCIAS ---" << endl;
    if (base.qtdOcorrencias == 0) {
        cout << "[AVISO] Nenhuma ocorrencia cadastrada." << endl;
        return;
    }

    cout << "1 - Insertion Sort  [O(n^2)]" << endl;
    cout << "2 - Merge Sort      [O(n log n)]" << endl;
    int alg = lerInteiroNoIntervalo("Algoritmo: ", 1, 2);

    cout << "1 - Ordenar por ID" << endl;
    cout << "2 - Ordenar por Gravidade" << endl;
    cout << "3 - Ordenar por Ano" << endl;
    cout << "4 - Ordenar por Tipo" << endl;
    int opCrit = lerInteiroNoIntervalo("Criterio: ", 1, 4);

    CriterioOrdenacaoOcorrencia crit = OCORRENCIA_ORDENADA_ID;
    if (opCrit == 2) crit = OCORRENCIA_ORDENADA_GRAVIDADE;
    if (opCrit == 3) crit = OCORRENCIA_ORDENADA_ANO;
    if (opCrit == 4) crit = OCORRENCIA_ORDENADA_TIPO;

    MetricasOrdenacao m;
    if (alg == ALG_INSERTION_SORT) {
        m = insertionSortOcorrencias(base.ocorrencias, base.qtdOcorrencias, crit);
    } else {
        m = mergeSortOcorrencias(base.ocorrencias, base.qtdOcorrencias, crit);
    }

    base.estadoOrdenacaoOcorrencias = crit;

    cout << "\n[OK] Ocorrencias ordenadas com sucesso!" << endl;
    cout << "Registros:     " << base.qtdOcorrencias << endl;
    cout << "Comparacoes:   " << m.comparacoes << endl;
    cout << "Movimentacoes: " << m.movimentacoes << endl;
    cout << "Tempo (ms):    " << m.tempoMs << endl;

    int amostra = base.qtdOcorrencias;
    if (amostra > 5) amostra = 5;

    cout << "\nPrimeiras " << amostra << " ocorrencias:" << endl;
    for (int i = 0; i < amostra; i++) {
        exibirOcorrencia(base.ocorrencias[i]);
    }
}
