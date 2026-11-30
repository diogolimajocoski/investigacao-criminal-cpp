#include "consultas.h"
#include "cadastros.h"

#include <iostream>

using namespace std;

char paraMinuscula(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + 32;
    }
    return c;
}

bool textosIguaisSemCase(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (paraMinuscula(a[i]) != paraMinuscula(b[i])) {
            return false;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

// --- BUSCA SEQUENCIAL (O(n)) ---

int buscarPessoaSequencial(const Pessoa pessoas[], int qtd, int idAlvo, int& comparacoes) {
    comparacoes = 0;
    for (int i = 0; i < qtd; i++) {
        comparacoes++;
        if (pessoas[i].id == idAlvo) {
            return i;
        }
    }
    return -1;
}

int buscarPessoaSequencial(const Pessoa pessoas[], int qtd, int idAlvo) {
    int descarte = 0;
    return buscarPessoaSequencial(pessoas, qtd, idAlvo, descarte);
}

int buscarOcorrenciaSequencial(const Ocorrencia ocorrencias[], int qtd, int idAlvo, int& comparacoes) {
    comparacoes = 0;
    for (int i = 0; i < qtd; i++) {
        comparacoes++;
        if (ocorrencias[i].id == idAlvo) {
            return i;
        }
    }
    return -1;
}

int buscarOcorrenciaSequencial(const Ocorrencia ocorrencias[], int qtd, int idAlvo) {
    int descarte = 0;
    return buscarOcorrenciaSequencial(ocorrencias, qtd, idAlvo, descarte);
}

int buscarEvidenciaSequencial(const Evidencia evidencias[], int qtd, int idAlvo) {
    for (int i = 0; i < qtd; i++) {
        if (evidencias[i].id == idAlvo) {
            return i;
        }
    }
    return -1;
}

// --- BUSCA BINARIA (O(log n)) ---

int buscarPessoaBinaria(const Pessoa pessoas[], int qtd, int idAlvo, int& comparacoes) {
    int inicio = 0;
    int fim = qtd - 1;
    comparacoes = 0;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        comparacoes++;

        if (pessoas[meio].id == idAlvo) {
            return meio;
        }
        if (pessoas[meio].id < idAlvo) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    return -1;
}

int buscarOcorrenciaBinaria(const Ocorrencia ocorrencias[], int qtd, int idAlvo, int& comparacoes) {
    int inicio = 0;
    int fim = qtd - 1;
    comparacoes = 0;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        comparacoes++;

        if (ocorrencias[meio].id == idAlvo) {
            return meio;
        }
        if (ocorrencias[meio].id < idAlvo) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    return -1;
}

// --- EXIBICAO DE REGISTROS ---

const char* nomeGravidade(int gravidade) {
    if (gravidade == 1) return "Muito baixa";
    if (gravidade == 2) return "Baixa";
    if (gravidade == 3) return "Media";
    if (gravidade == 4) return "Alta";
    if (gravidade == 5) return "Muito alta";
    return "Desconhecida";
}

void exibirPessoa(const Pessoa& p) {
    cout << "ID: " << p.id
         << " | Nome: " << p.nome
         << " | Idade: " << p.idade
         << " | Cidade: " << p.cidade << endl;
}

void exibirOcorrencia(const Ocorrencia& o) {
    cout << "ID: " << o.id
         << " | Tipo: " << o.tipo
         << " | Local: " << o.local
         << " | Gravidade: " << o.gravidade << " (" << nomeGravidade(o.gravidade) << ")"
         << " | Ano: " << o.ano << endl;
}

void exibirEvidencia(const Evidencia& e) {
    cout << "ID: " << e.id
         << " | Ocorrencia: " << e.idOcorrencia
         << " | Relevancia: " << e.relevancia
         << " | Descricao: " << e.descricao;

    if (e.qtdRelacionadas > 0) {
        cout << " | Relacionadas: [";
        for (int i = 0; i < e.qtdRelacionadas; i++) {
            cout << e.relacionadas[i];
            if (i + 1 < e.qtdRelacionadas) cout << ", ";
        }
        cout << "]";
    }
    cout << endl;
}

// --- MENUS DE CONSULTA ---

void consultarPessoaMenu(const BaseDados& base) {
    cout << "\n--- BUSCAR PESSOA ---" << endl;
    if (base.qtdPessoas == 0) {
        cout << "[AVISO] Nenhuma pessoa cadastrada." << endl;
        return;
    }

    cout << "1 - Busca sequencial por ID" << endl;
    cout << "2 - Busca binaria por ID (exige ordenacao previa)" << endl;
    int metodo = lerInteiroNoIntervalo("Metodo: ", 1, 2);

    if (metodo == 2 && base.estadoOrdenacaoPessoas != PESSOA_ORDENADA_ID) {
        cout << "[ERRO] Ordene as pessoas por ID na opcao 6 antes da busca binaria." << endl;
        return;
    }

    int idAlvo = lerInteiroSeguro("ID da pessoa: ");
    int comparacoes = 0;
    int idx = -1;

    if (metodo == 1) {
        idx = buscarPessoaSequencial(base.pessoas, base.qtdPessoas, idAlvo, comparacoes);
    } else {
        idx = buscarPessoaBinaria(base.pessoas, base.qtdPessoas, idAlvo, comparacoes);
    }

    if (idx != -1) {
        cout << "\nPessoa encontrada!" << endl;
        exibirPessoa(base.pessoas[idx]);
    } else {
        cout << "\nPessoa com ID " << idAlvo << " nao encontrada." << endl;
    }
    cout << "Comparacoes realizadas: " << comparacoes << endl;
}

void buscarOcorrenciasMultiCriterio(const BaseDados& base) {
    cout << "\n--- BUSCA POR MULTIPLOS CRITERIOS ---" << endl;
    int gravMin = lerInteiroNoIntervalo("Gravidade minima (1 a 5): ", GRAVIDADE_MIN, GRAVIDADE_MAX);
    int anoMin = lerInteiroNoIntervalo("Ano minimo (1900 a 2026): ", ANO_MIN, ANO_MAX);

    char tipoFiltro[50];
    cout << "Tipo exato (digite 0 para todos): ";
    cin >> tipoFiltro;

    bool filtrarTipo = !textosIguaisSemCase(tipoFiltro, "0");
    int encontradas = 0;

    for (int i = 0; i < base.qtdOcorrencias; i++) {
        Ocorrencia o = base.ocorrencias[i];
        bool passaGravidade = o.gravidade >= gravMin;
        bool passaAno = o.ano >= anoMin;
        bool passaTipo = !filtrarTipo || textosIguaisSemCase(o.tipo, tipoFiltro);

        if (passaGravidade && passaAno && passaTipo) {
            encontradas++;
            if (encontradas <= 20) exibirOcorrencia(o);
        }
    }

    if (encontradas == 0) {
        cout << "Nenhuma ocorrencia encontrada." << endl;
    } else {
        cout << "Total encontrado: " << encontradas << endl;
    }
}

void consultarOcorrenciaMenu(const BaseDados& base) {
    cout << "\n--- BUSCAR OCORRENCIA ---" << endl;
    if (base.qtdOcorrencias == 0) {
        cout << "[AVISO] Nenhuma ocorrencia cadastrada." << endl;
        return;
    }

    cout << "1 - Busca sequencial por ID" << endl;
    cout << "2 - Busca binaria por ID (exige ordenacao previa)" << endl;
    cout << "3 - Busca por multiplos criterios (gravidade, ano e tipo)" << endl;
    int metodo = lerInteiroNoIntervalo("Metodo: ", 1, 3);

    if (metodo == 3) {
        buscarOcorrenciasMultiCriterio(base);
        return;
    }

    if (metodo == 2 && base.estadoOrdenacaoOcorrencias != OCORRENCIA_ORDENADA_ID) {
        cout << "[ERRO] Ordene as ocorrencias por ID na opcao 7 antes da busca binaria." << endl;
        return;
    }

    int idAlvo = lerInteiroSeguro("ID da ocorrencia: ");
    int comparacoes = 0;
    int idx = -1;

    if (metodo == 1) {
        idx = buscarOcorrenciaSequencial(base.ocorrencias, base.qtdOcorrencias, idAlvo, comparacoes);
    } else {
        idx = buscarOcorrenciaBinaria(base.ocorrencias, base.qtdOcorrencias, idAlvo, comparacoes);
    }

    if (idx != -1) {
        cout << "\nOcorrencia encontrada!" << endl;
        exibirOcorrencia(base.ocorrencias[idx]);
    } else {
        cout << "\nOcorrencia com ID " << idAlvo << " nao encontrada." << endl;
    }
    cout << "Comparacoes realizadas: " << comparacoes << endl;
}

void listarEvidenciasDeOcorrencia(const BaseDados& base) {
    cout << "\n--- LISTAR EVIDENCIAS DE UMA OCORRENCIA ---" << endl;
    if (base.qtdOcorrencias == 0) {
        cout << "[AVISO] Nenhuma ocorrencia cadastrada." << endl;
        return;
    }

    int idOc = lerInteiroSeguro("ID da ocorrencia: ");
    int idxOc = buscarOcorrenciaSequencial(base.ocorrencias, base.qtdOcorrencias, idOc);
    if (idxOc == -1) {
        cout << "[ERRO] Ocorrencia " << idOc << " nao encontrada." << endl;
        return;
    }

    cout << "\nOcorrencia:" << endl;
    exibirOcorrencia(base.ocorrencias[idxOc]);
    cout << "Evidencias:" << endl;

    int total = 0;
    for (int i = 0; i < base.qtdEvidencias; i++) {
        if (base.evidencias[i].idOcorrencia == idOc) {
            exibirEvidencia(base.evidencias[i]);
            total++;
        }
    }

    if (total == 0) {
        cout << "[AVISO] Nenhuma evidencia cadastrada para esta ocorrencia." << endl;
    } else {
        cout << "Total: " << total << " evidencia(s)." << endl;
    }
}

void exibirResumoBase(const BaseDados& base) {
    cout << "\n--- RESUMO DA BASE DE DADOS ---" << endl;
    cout << "Pessoas:     " << base.qtdPessoas << " / " << MAX_PESSOAS << endl;
    cout << "Ocorrencias: " << base.qtdOcorrencias << " / " << MAX_OCORRENCIAS << endl;
    cout << "Evidencias:  " << base.qtdEvidencias << " / " << MAX_EVIDENCIAS << endl;

    cout << "Ordenacao Pessoas:     ";
    if (base.estadoOrdenacaoPessoas == PESSOA_ORDENADA_ID) cout << "Por ID" << endl;
    else if (base.estadoOrdenacaoPessoas == PESSOA_ORDENADA_NOME) cout << "Por Nome" << endl;
    else cout << "Nao ordenada" << endl;

    cout << "Ordenacao Ocorrencias: ";
    if (base.estadoOrdenacaoOcorrencias == OCORRENCIA_ORDENADA_ID) cout << "Por ID" << endl;
    else if (base.estadoOrdenacaoOcorrencias == OCORRENCIA_ORDENADA_GRAVIDADE) cout << "Por Gravidade" << endl;
    else if (base.estadoOrdenacaoOcorrencias == OCORRENCIA_ORDENADA_ANO) cout << "Por Ano" << endl;
    else if (base.estadoOrdenacaoOcorrencias == OCORRENCIA_ORDENADA_TIPO) cout << "Por Tipo" << endl;
    else cout << "Nao ordenada" << endl;

    int amostra = base.qtdOcorrencias;
    if (amostra > 5) amostra = 5;

    if (amostra > 0) {
        cout << "\nPrimeiras " << amostra << " ocorrencias:" << endl;
        for (int i = 0; i < amostra; i++) {
            exibirOcorrencia(base.ocorrencias[i]);
        }
    }
}
