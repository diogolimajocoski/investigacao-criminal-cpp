#include "cadastros.h"
#include "consultas.h"

#include <iostream>

using namespace std;

void copiarMensagem(char destino[], const char origem[]) {
    int i = 0;
    while (origem[i] != '\0') {
        destino[i] = origem[i];
        i++;
    }
    destino[i] = '\0';
}

void definirErro(char erro[], const char mensagem[]) {
    if (erro != nullptr) {
        copiarMensagem(erro, mensagem);
    }
}

// --- GERENCIAMENTO DE MEMORIA ---

void inicializarBase(BaseDados& base) {
    base.pessoas = new Pessoa[MAX_PESSOAS];
    base.qtdPessoas = 0;
    base.estadoOrdenacaoPessoas = PESSOA_NAO_ORDENADA;

    base.ocorrencias = new Ocorrencia[MAX_OCORRENCIAS];
    base.qtdOcorrencias = 0;
    base.estadoOrdenacaoOcorrencias = OCORRENCIA_NAO_ORDENADA;

    base.evidencias = new Evidencia[MAX_EVIDENCIAS];
    base.qtdEvidencias = 0;
}

void liberarBase(BaseDados& base) {
    delete[] base.pessoas;
    delete[] base.ocorrencias;
    delete[] base.evidencias;

    base.pessoas = nullptr;
    base.ocorrencias = nullptr;
    base.evidencias = nullptr;
    base.qtdPessoas = 0;
    base.qtdOcorrencias = 0;
    base.qtdEvidencias = 0;
}

void limparBase(BaseDados& base) {
    base.qtdPessoas = 0;
    base.estadoOrdenacaoPessoas = PESSOA_NAO_ORDENADA;

    base.qtdOcorrencias = 0;
    base.estadoOrdenacaoOcorrencias = OCORRENCIA_NAO_ORDENADA;

    base.qtdEvidencias = 0;
}

// --- LEITURA E VALIDACAO DE ENTRADA ---

void limparBufferEntrada() {
    cin.clear();
    cin.ignore(10000, '\n');
}

int lerInteiroSeguro(const char* mensagem) {
    int valor;
    while (true) {
        cout << mensagem;
        if (cin >> valor) {
            limparBufferEntrada();
            return valor;
        }
        cout << "[ERRO] Entrada invalida. Digite um numero inteiro." << endl;
        limparBufferEntrada();
    }
}

int lerInteiroNoIntervalo(const char* mensagem, int minimo, int maximo) {
    while (true) {
        int valor = lerInteiroSeguro(mensagem);
        if (valor >= minimo && valor <= maximo) {
            return valor;
        }
        cout << "[ERRO] Digite um valor entre " << minimo << " e " << maximo << "." << endl;
    }
}

bool textoEstaVazio(const char* texto) {
    if (texto == nullptr) return true;
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] != ' ' && texto[i] != '\t' && texto[i] != '\n' && texto[i] != '\r') {
            return false;
        }
    }
    return true;
}

void lerTextoObrigatorio(const char* mensagem, char destino[]) {
    while (true) {
        cout << mensagem;
        cin >> destino;
        limparBufferEntrada();

        if (!textoEstaVazio(destino)) return;
        cout << "[ERRO] Este campo e obrigatorio e nao pode ficar vazio." << endl;
    }
}

// --- INSERCAO COM VALIDACOES ---

bool inserirPessoa(BaseDados& base, const Pessoa& novaPessoa, char erro[]) {
    if (base.qtdPessoas >= MAX_PESSOAS) {
        definirErro(erro, "Limite maximo de pessoas atingido.");
        return false;
    }
    if (novaPessoa.id <= 0) {
        definirErro(erro, "ID da pessoa deve ser maior que zero.");
        return false;
    }
    if (buscarPessoaSequencial(base.pessoas, base.qtdPessoas, novaPessoa.id) != -1) {
        definirErro(erro, "Ja existe uma pessoa cadastrada com este ID.");
        return false;
    }
    if (textoEstaVazio(novaPessoa.nome) || textoEstaVazio(novaPessoa.cidade)) {
        definirErro(erro, "Nome e cidade sao obrigatorios.");
        return false;
    }
    if (novaPessoa.idade < IDADE_MIN || novaPessoa.idade > IDADE_MAX) {
        definirErro(erro, "Idade fora da faixa valida (18 a 130).");
        return false;
    }

    base.pessoas[base.qtdPessoas] = novaPessoa;
    base.qtdPessoas++;
    base.estadoOrdenacaoPessoas = PESSOA_NAO_ORDENADA;
    return true;
}

bool inserirOcorrencia(BaseDados& base, const Ocorrencia& novaOcorrencia, char erro[]) {
    if (base.qtdOcorrencias >= MAX_OCORRENCIAS) {
        definirErro(erro, "Limite maximo de ocorrencias atingido.");
        return false;
    }
    if (novaOcorrencia.id <= 0) {
        definirErro(erro, "ID da ocorrencia deve ser maior que zero.");
        return false;
    }
    if (buscarOcorrenciaSequencial(base.ocorrencias, base.qtdOcorrencias, novaOcorrencia.id) != -1) {
        definirErro(erro, "Ja existe uma ocorrencia cadastrada com este ID.");
        return false;
    }
    if (textoEstaVazio(novaOcorrencia.tipo) || textoEstaVazio(novaOcorrencia.local)) {
        definirErro(erro, "Tipo e local sao obrigatorios.");
        return false;
    }
    if (novaOcorrencia.gravidade < GRAVIDADE_MIN || novaOcorrencia.gravidade > GRAVIDADE_MAX) {
        definirErro(erro, "Gravidade invalida (use valores de 1 a 5).");
        return false;
    }
    if (novaOcorrencia.ano < ANO_MIN || novaOcorrencia.ano > ANO_MAX) {
        definirErro(erro, "Ano invalido (use valores de 1900 a 2026).");
        return false;
    }

    base.ocorrencias[base.qtdOcorrencias] = novaOcorrencia;
    base.qtdOcorrencias++;
    base.estadoOrdenacaoOcorrencias = OCORRENCIA_NAO_ORDENADA;
    return true;
}

bool inserirEvidencia(BaseDados& base, const Evidencia& novaEvidencia, char erro[]) {
    if (base.qtdEvidencias >= MAX_EVIDENCIAS) {
        definirErro(erro, "Limite maximo de evidencias atingido.");
        return false;
    }
    if (novaEvidencia.id <= 0) {
        definirErro(erro, "ID da evidencia deve ser maior que zero.");
        return false;
    }
    if (buscarEvidenciaSequencial(base.evidencias, base.qtdEvidencias, novaEvidencia.id) != -1) {
        definirErro(erro, "Ja existe uma evidencia cadastrada com este ID.");
        return false;
    }
    if (buscarOcorrenciaSequencial(base.ocorrencias, base.qtdOcorrencias, novaEvidencia.idOcorrencia) == -1) {
        definirErro(erro, "Ocorrencia informada nao existe. Cadastro impedido.");
        return false;
    }
    if (textoEstaVazio(novaEvidencia.descricao)) {
        definirErro(erro, "Descricao da evidencia nao pode ficar vazia.");
        return false;
    }
    if (novaEvidencia.relevancia < RELEVANCIA_MIN || novaEvidencia.relevancia > RELEVANCIA_MAX) {
        definirErro(erro, "Relevancia fora da faixa permitida (1 a 10).");
        return false;
    }

    base.evidencias[base.qtdEvidencias] = novaEvidencia;
    base.qtdEvidencias++;
    return true;
}

bool vincularEvidencias(BaseDados& base, int idOrigem, int idDestino, char erro[]) {
    if (idOrigem == idDestino) {
        definirErro(erro, "Uma evidencia nao pode ser relacionada a ela mesma.");
        return false;
    }

    int idxOrigem = buscarEvidenciaSequencial(base.evidencias, base.qtdEvidencias, idOrigem);
    int idxDestino = buscarEvidenciaSequencial(base.evidencias, base.qtdEvidencias, idDestino);

    if (idxOrigem == -1 || idxDestino == -1) {
        definirErro(erro, "Evidencia de origem ou destino nao encontrada.");
        return false;
    }

    if (base.evidencias[idxOrigem].qtdRelacionadas >= MAX_RELACIONADAS) {
        definirErro(erro, "Limite maximo de relacoes atingido para esta evidencia.");
        return false;
    }

    for (int i = 0; i < base.evidencias[idxOrigem].qtdRelacionadas; i++) {
        if (base.evidencias[idxOrigem].relacionadas[i] == idDestino) {
            definirErro(erro, "Esta relacao ja foi cadastrada anteriormente.");
            return false;
        }
    }

    int pos = base.evidencias[idxOrigem].qtdRelacionadas;
    base.evidencias[idxOrigem].relacionadas[pos] = idDestino;
    base.evidencias[idxOrigem].qtdRelacionadas++;
    return true;
}

// --- MENUS INTERATIVOS DE CADASTRO ---

void cadastrarPessoa(BaseDados& base) {
    cout << "\n--- CADASTRAR PESSOA ---" << endl;
    if (base.qtdPessoas >= MAX_PESSOAS) {
        cout << "[ERRO] Capacidade maxima de pessoas atingida." << endl;
        return;
    }

    Pessoa p;
    p.id = lerInteiroSeguro("ID da pessoa (inteiro > 0): ");
    if (p.id <= 0 || buscarPessoaSequencial(base.pessoas, base.qtdPessoas, p.id) != -1) {
        cout << "[ERRO] ID invalido ou ja cadastrado." << endl;
        return;
    }

    lerTextoObrigatorio("Nome (sem espacos): ", p.nome);
    p.idade = lerInteiroNoIntervalo("Idade (18 a 130): ", IDADE_MIN, IDADE_MAX);
    lerTextoObrigatorio("Cidade (sem espacos): ", p.cidade);

    char erro[120];
    if (inserirPessoa(base, p, erro)) {
        cout << "[OK] Pessoa cadastrada com sucesso!" << endl;
    } else {
        cout << "[ERRO] " << erro << endl;
    }
}

void cadastrarOcorrencia(BaseDados& base) {
    cout << "\n--- CADASTRAR OCORRENCIA ---" << endl;
    if (base.qtdOcorrencias >= MAX_OCORRENCIAS) {
        cout << "[ERRO] Capacidade maxima de ocorrencias atingida." << endl;
        return;
    }

    Ocorrencia o;
    o.id = lerInteiroSeguro("ID da ocorrencia (inteiro > 0): ");
    if (o.id <= 0 || buscarOcorrenciaSequencial(base.ocorrencias, base.qtdOcorrencias, o.id) != -1) {
        cout << "[ERRO] ID invalido ou ja cadastrado." << endl;
        return;
    }

    lerTextoObrigatorio("Tipo (ex: Furto, Roubo, Fraude): ", o.tipo);
    lerTextoObrigatorio("Local (sem espacos): ", o.local);
    cout << "Gravidade: 1-Muito baixa | 2-Baixa | 3-Media | 4-Alta | 5-Muito alta" << endl;
    o.gravidade = lerInteiroNoIntervalo("Gravidade (1 a 5): ", GRAVIDADE_MIN, GRAVIDADE_MAX);
    o.ano = lerInteiroNoIntervalo("Ano (1900 a 2026): ", ANO_MIN, ANO_MAX);

    char erro[120];
    if (inserirOcorrencia(base, o, erro)) {
        cout << "[OK] Ocorrencia cadastrada com sucesso!" << endl;
    } else {
        cout << "[ERRO] " << erro << endl;
    }
}

void cadastrarEvidencia(BaseDados& base) {
    cout << "\n--- CADASTRAR EVIDENCIA ---" << endl;
    if (base.qtdEvidencias >= MAX_EVIDENCIAS) {
        cout << "[ERRO] Capacidade maxima de evidencias atingida." << endl;
        return;
    }
    if (base.qtdOcorrencias == 0) {
        cout << "[AVISO] Cadastre uma ocorrencia primeiro." << endl;
        return;
    }

    Evidencia e;
    e.qtdRelacionadas = 0;

    e.idOcorrencia = lerInteiroSeguro("ID da ocorrencia associada: ");
    int idxOc = buscarOcorrenciaSequencial(base.ocorrencias, base.qtdOcorrencias, e.idOcorrencia);
    if (idxOc == -1) {
        cout << "[ERRO] Ocorrencia " << e.idOcorrencia << " nao encontrada. Cadastro impedido." << endl;
        return;
    }

    cout << "Ocorrencia encontrada: [" << base.ocorrencias[idxOc].tipo
         << " - " << base.ocorrencias[idxOc].local << "]" << endl;

    e.id = lerInteiroSeguro("ID da evidencia (inteiro > 0): ");
    if (e.id <= 0 || buscarEvidenciaSequencial(base.evidencias, base.qtdEvidencias, e.id) != -1) {
        cout << "[ERRO] ID invalido ou ja cadastrado." << endl;
        return;
    }

    lerTextoObrigatorio("Descricao (sem espacos): ", e.descricao);
    e.relevancia = lerInteiroNoIntervalo("Nivel de relevancia (1 a 10): ", RELEVANCIA_MIN, RELEVANCIA_MAX);

    char erro[120];
    if (!inserirEvidencia(base, e, erro)) {
        cout << "[ERRO] " << erro << endl;
        return;
    }

    cout << "[OK] Evidencia cadastrada com sucesso!" << endl;

    if (base.qtdEvidencias > 1) {
        int vincular = lerInteiroNoIntervalo("Deseja relacionar a outras evidencias? (1-Sim / 0-Nao): ", 0, 1);
        while (vincular == 1) {
            int idRel = lerInteiroSeguro("ID da evidencia relacionada (0 para parar): ");
            if (idRel == 0) break;

            if (vincularEvidencias(base, e.id, idRel, erro)) {
                cout << "[OK] Relacao criada: Evidencia " << e.id << " -> Evidencia " << idRel << endl;
            } else {
                cout << "[ERRO] " << erro << endl;
            }
        }
    }
}
