#include "simulacao.h"
#include "cadastros.h"
#include "ordenacao.h"

#include <iostream>
#include <iomanip>
#include <cstdlib>

using namespace std;

const char* NOMES[] = {
    "Ana Silva", "Bruno Costa", "Carla Mendes", "Daniel Oliveira",
    "Eduarda Lima", "Felipe Rocha", "Gabriela Alves", "Henrique Dias"
};

const char* CIDADES[] = {
    "Guarapuava", "Curitiba", "Londrina", "Maringa", "Ponta Grossa", "Cascavel"
};

const char* TIPOS_CRIME[] = {
    "Furto", "Roubo", "Fraude", "Estelionato", "Dano", "Invasao"
};

const char* LOCAIS[] = {
    "Centro", "Bairro Batel", "Bairro Santa Cruz", "Zona Industrial", "Terminal Urbano"
};

const char* DESCRICOES[] = {
    "Imagem de camera", "Impressao digital", "Depoimento de testemunha",
    "Registro telefonico", "Nota fiscal apreendida", "Log de acesso"
};

void copiarTexto(char destino[], const char origem[]) {
    int i = 0;
    while (origem[i] != '\0') {
        destino[i] = origem[i];
        i++;
    }
    destino[i] = '\0';
}

void embaralharIds(int ids[], int qtd) {
    for (int i = 0; i < qtd; i++) {
        ids[i] = i + 1;
    }
    for (int i = qtd - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int aux = ids[i];
        ids[i] = ids[j];
        ids[j] = aux;
    }
}

void gerarVetorOcorrenciasTeste(Ocorrencia* destino, int qtd, int semente) {
    srand(semente);
    int* ids = new int[qtd];
    embaralharIds(ids, qtd);

    for (int i = 0; i < qtd; i++) {
        destino[i].id = ids[i];
        copiarTexto(destino[i].tipo, TIPOS_CRIME[rand() % 6]);
        copiarTexto(destino[i].local, LOCAIS[rand() % 5]);
        destino[i].gravidade = (rand() % 5) + 1;
        destino[i].ano = 2018 + (rand() % 9);
    }

    delete[] ids;
}

void gerarDadosSimulados(BaseDados& base, int qtdPessoas, int qtdOcorrencias, int qtdEvidencias, int semente) {
    if (qtdPessoas > MAX_PESSOAS) qtdPessoas = MAX_PESSOAS;
    if (qtdOcorrencias > MAX_OCORRENCIAS) qtdOcorrencias = MAX_OCORRENCIAS;
    if (qtdEvidencias > MAX_EVIDENCIAS) qtdEvidencias = MAX_EVIDENCIAS;

    limparBase(base);
    srand(semente);

    if (qtdPessoas > 0) {
        int* idsP = new int[qtdPessoas];
        embaralharIds(idsP, qtdPessoas);

        for (int i = 0; i < qtdPessoas; i++) {
            base.pessoas[i].id = idsP[i];
            copiarTexto(base.pessoas[i].nome, NOMES[rand() % 8]);
            base.pessoas[i].idade = 18 + (rand() % 60);
            copiarTexto(base.pessoas[i].cidade, CIDADES[rand() % 6]);
        }
        delete[] idsP;
        base.qtdPessoas = qtdPessoas;
    }

    if (qtdOcorrencias > 0) {
        gerarVetorOcorrenciasTeste(base.ocorrencias, qtdOcorrencias, semente + 7);
        base.qtdOcorrencias = qtdOcorrencias;
    }

    if (qtdEvidencias > 0 && qtdOcorrencias > 0) {
        for (int i = 0; i < qtdEvidencias; i++) {
            Evidencia e;
            e.id = i + 1;
            e.idOcorrencia = base.ocorrencias[rand() % qtdOcorrencias].id;
            copiarTexto(e.descricao, DESCRICOES[rand() % 6]);
            e.relevancia = (rand() % 10) + 1;
            e.qtdRelacionadas = 0;

            if (i > 0 && (rand() % 100) < 40) {
                e.relacionadas[e.qtdRelacionadas] = (rand() % i) + 1;
                e.qtdRelacionadas++;
            }

            base.evidencias[i] = e;
        }
        base.qtdEvidencias = qtdEvidencias;
    }

    base.estadoOrdenacaoPessoas = PESSOA_NAO_ORDENADA;
    base.estadoOrdenacaoOcorrencias = OCORRENCIA_NAO_ORDENADA;
}

void menuGeradorSimulacao(BaseDados& base) {
    cout << "\n--- GERADOR DE DADOS PARA SIMULACAO ---" << endl;
    cout << "1 - Carga pequena (100 pessoas, 50 ocorrencias, 150 evidencias)" << endl;
    cout << "2 - Carga padrao  (10.000 pessoas, 5.000 ocorrencias, 20.000 evidencias)" << endl;
    cout << "3 - Carga grande  (50.000 pessoas, 50.000 ocorrencias, 50.000 evidencias)" << endl;
    cout << "0 - Cancelar" << endl;

    int op = lerInteiroNoIntervalo("Escolha uma opcao: ", 0, 3);
    if (op == 0) return;

    if (op == 1) gerarDadosSimulados(base, 100, 50, 150, 42);
    if (op == 2) gerarDadosSimulados(base, 10000, 5000, 20000, 42);
    if (op == 3) gerarDadosSimulados(base, 50000, 50000, 50000, 42);

    cout << "[OK] Dados gerados: " << base.qtdPessoas << " pessoas, "
         << base.qtdOcorrencias << " ocorrencias e "
         << base.qtdEvidencias << " evidencias." << endl;
}

void imprimirLinhaTabela(const char* algoritmo, int registros, const MetricasOrdenacao& m) {
    cout << left << setw(16) << algoritmo
         << " | " << right << setw(10) << registros
         << " | " << right << setw(15) << m.comparacoes
         << " | " << right << setw(15) << m.movimentacoes
         << " | " << right << setw(10) << fixed << setprecision(2) << m.tempoMs << " ms"
         << endl;
}

void executarRelatorioDesempenho() {
    const int volumes[] = {1000, 5000, 10000, 50000};

    cout << "\n================================================================================" << endl;
    cout << " RELATORIO DE DESEMPENHO (Insertion Sort vs Merge Sort - Ocorrencias por ID)" << endl;
    cout << "================================================================================" << endl;
    cout << left << setw(16) << "Algoritmo"
         << " | " << right << setw(10) << "Registros"
         << " | " << right << setw(15) << "Comparacoes"
         << " | " << right << setw(15) << "Movimentacoes"
         << " | " << right << setw(13) << "Tempo" << endl;
    cout << "--------------------------------------------------------------------------------" << endl;

    for (int v = 0; v < 4; v++) {
        int n = volumes[v];
        Ocorrencia* original = new Ocorrencia[n];
        Ocorrencia* copia = new Ocorrencia[n];

        gerarVetorOcorrenciasTeste(original, n, 12345 + n);

        for (int i = 0; i < n; i++) copia[i] = original[i];
        MetricasOrdenacao mIns = insertionSortOcorrencias(copia, n, OCORRENCIA_ORDENADA_ID);
        imprimirLinhaTabela("Insertion Sort", n, mIns);

        for (int i = 0; i < n; i++) copia[i] = original[i];
        MetricasOrdenacao mMerge = mergeSortOcorrencias(copia, n, OCORRENCIA_ORDENADA_ID);
        imprimirLinhaTabela("Merge Sort", n, mMerge);

        cout << "--------------------------------------------------------------------------------" << endl;

        delete[] copia;
        delete[] original;
    }

    cout << "Conclusao: Insertion Sort cresce em O(n^2) e Merge Sort em O(n log n)." << endl;
}
